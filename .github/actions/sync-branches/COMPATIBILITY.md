# Branch sync compatibility

The checker is read-only. It does not install workflows, dispatch runs, create
PRs/issues, change settings, or grant bypasses. Git analysis uses an isolated
temporary bare repository rather than your worktree.

## Run before installation

Prerequisites: Python 3, Git with `merge-tree --write-tree`, authenticated GitHub
CLI, and the checker dependency:

```bash
python3 -m pip install -r tools/requirements-sync-compatibility.txt
python3 tools/check-sync-compatibility.py check \
  --repo rdk-e/entos-appmanagers --action-ref actions-v1 \
  --source develop --target main --credential-kind pat --json > appmanagers.json
python3 tools/check-sync-compatibility.py check \
  --repo rdk-e/rdk-window-manager-extensions --action-ref actions-v1 \
  --source develop --target main --credential-kind github-token --json > window-manager.json
python3 tools/check-sync-compatibility.py compare appmanagers.json window-manager.json
```

Omit `--action-ref` to assess the installed caller rather than a proposed release.
No release bundle or existing caller is required for a proposed installation.
Use `--runner` for another runner label and `--require-downstream` if sync writes
must trigger downstream Actions checks/releases.

The default escalation profile is `pr-and-issue`. A readable `has_issues: false`
is a confirmed required blocker for that profile, not an unknown grant. The
owner can approve enabling Issues or explicitly choose a reviewed PR-only profile:

```bash
python3 tools/check-sync-compatibility.py check \
  --repo OWNER/REPO --action-ref REVIEWED_SHA --fallback-mode pr-only \
  --credential-kind github-token
```

PR-only makes Issues availability non-required, but requires verification that
the chosen action/adapter exposes `fallback_mode` and that the runtime can
create/update a fallback PR. Unsupported revisions fail; unreadable definitions
remain unknown. Without a proposed reference/bundle, the installed caller's
profile is used, and an explicit conflicting override is not accepted as a
matching installation. Dynamic installed profiles remain unknown.
The assessment flag does not modify the caller or settings; explicitly set
`fallback_mode: pr-only` in the reviewed caller before execution.
Existing generated callers retain the default profile unless separately changed.

The default inspection credential is **not** assumed to be the runtime credential.
`--runtime-actor` is only a declaration. For a PAT you intentionally run the checker
with as the proposed runtime credential, explicitly add
`--use-inspection-credential-as-runtime`; the user endpoint verifies its principal.
Do not pass token values on command lines. App identity/grants, team-based bypasses,
private action runner authorization, and inaccessible administrative settings can
require administrator verification. A PAT's user identity alone does not establish
all token scopes or future token validity.

## Report contract

JSON schema version 1 includes repository, branches, observation time,
inspection/runtime identity, installed/proposed action refs and current resolved
SHA, compatibility, current sync readiness, and stable sorted check identifiers.
Each check contains status, severity, required flag, value, evidence, and remediation.
Token policy contains reference names, not secret values.

- Check statuses: `pass`, `fail`, `unknown`, `not-applicable`.
- Overall: `incompatible` if any required check fails; otherwise `unknown` if any
  required check is unknown; otherwise `compatible`.
- Current readiness: `already-synced`, `mergeable`, `conflicted`, `unknown`.
  Content conflicts and current ancestry are distinct from installation compatibility.
- Exit codes: **0** compatible, **2** incompatible, **3** unknown, **1** invalid
  invocation or assessment execution failure.
- JSON goes to stdout; execution diagnostics go to stderr. Expected policy/API
  visibility failures remain findings instead of being silently discarded.

A readable endpoint establishes visibility, not necessarily runtime authority.
`policy.*` checks evaluate applicable rules separately. Required unknown checks
must be resolved before claiming unattended compatibility. A 404 from an
administrative endpoint is ambiguous without independent administrator evidence.
Current refs and historical action SHAs are separate evidence.

## Turning the default output into an action plan

Run `check` without `--json` for a prioritized checklist rather than a list of
technical check IDs. Each item explains **why it matters**, its responsible
**owner**, the **action** to take, and how to **verify** the result. Related
credential checks and policy visibility gaps are grouped to avoid treating
one missing permission as several unrelated failures.

The checklist separates:

1. **Confirmed blockers**: fix these before installing.
2. **Missing evidence**: verify these before installing; an unreadable setting
   is not a confirmed configuration failure.
3. **Other follow-ups**: advisory findings, including existing-caller issues
   that do not block a proposed installation.

For example, a concurrency finding tells the workflow maintainer to share one
repository/source/target group across push and manual runs and set
`cancel-in-progress: false`. A policy finding names the observed rule types,
asks the administrator to verify the runtime identity's approved exceptions,
and requires a canary proving remote ancestry. An unreadable runner listing
asks the runner administrator to verify labels/access, not to replace a runner
that might already work.

Checks and evidence references remain available beneath each action. Use
`--json` for complete raw values; its schema and exit codes are unchanged.
After remediation, rerun the same command. Administrator confirmation of an
unobservable grant does not automatically turn an unknown API finding into a
machine-verified pass.

## Interpreting repository deltas

The 2026-12-09 sampled appmanagers run used `RDKE_GITHUB_TOKEN` with
`actions-v1` resolved to `c56cb6dc9fa9b6927a393a66616e2da456acc9ba`. Its push
succeeded with explicit rule-bypass messages.
Window-manager used `github.token` on push and `actions-v1.0.1` resolved to
`6c633962f32326a3c9815f4c80bb0958694e8e99`. Two inspected runs were rejected
by PR-only rules, updated an existing fallback, and deliberately failed.
Runner setup succeeded in both. Version, failure controls, and concurrency
also differ; they are not all demonstrated causes of the sampled rejection.

Historical failure does not prove permanent divergence: both sampled source
commits were contained in main at the later inspection. Similarly, a green job
with failure-on-intervention disabled is not proof of synchronization.
Sanitized regression examples are in
[`tools/fixtures/sync-compatibility.json`](../../tools/fixtures/sync-compatibility.json).

## Governance boundary

Use only an explicitly approved runtime identity and applicable bypass. PR-only,
linear-history, required-workflow, and legacy protections must all permit the
required ancestry-preserving merge. A PR-only bypass mode does not authorize
direct pushes. Never remove rules or switch to squash/rebase to make a checker
green. A fallback PR is escalation, not unattended completion.

Read-only assessment cannot guarantee a future write or infer secret validity.
Administrators should resolve unknown grants and authorize a pinned canary,
then verify actual remote ancestry and required downstream runs before rollout.

## Optional installation gate

Existing installer invocations remain offline-compatible unless
`--check-compatibility` is requested. The explicit gate runs before target writes
(and before cloning/checking out in the onboarding wrapper). Incompatible or
unknown assessments stop installation. Dependencies must already be installed;
the installers do not silently install Python packages.

```bash
bash tools/install-workflow.sh --workflow sync-develop-to-main \
  --repo-dir ../consumer --source-branch develop --target-branch main \
  --runner comcast-ubuntu-latest --check-compatibility --credential-kind pat

bash tools/onboard-oss-sync.sh onboard --repo-dir ../consumer \
  --bundle /path/to/sync-branches-1.2.3.tar.gz --check-compatibility \
  --credential-kind pat --no-pr
```

An unverified PAT declaration is intentionally unknown. When you intentionally
use the proposed runtime PAT to run the gate, add
`--use-inspection-credential-as-runtime` (and optionally `--runtime-actor LOGIN`).
That verifies the current principal, not every scope or future write.

Gate failures map to each installer's existing error contract:
by-reference installer **1**, bundle installer **3**, onboarding wrapper **6**.
The standalone check retains its distinct 0/1/2/3 codes. Onboarding JSON remains
on stdout and its compatibility diagnostics are on stderr.

The checker also accepts `--repo-dir` or `--repo-url` instead of `--repo`.
`--bundle` reads and checksums a local release without extracting or requiring
access to the private provider repo. Proposed source/target/runner values use
explicit overrides, then saved lock values for update/status/onboard/preflight,
then bundle defaults. A proposed by-reference installation uses `--action-ref`.
Unknown/dynamic caller expressions are not assumed compatible.

Run the focused checks from the repository root:

```bash
python3 -m unittest discover -s tools -p 'test_sync_*.py' -v
bash tools/test-install-automation-bundle.sh
bash tools/test-onboard-oss-sync.sh
```
