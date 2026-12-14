# Sync Branches Action

Automated branch synchronization that keeps a target branch (for example `main`) in sync with a source branch (for example `develop`).

Before installing, use the read-only [compatibility checker](COMPATIBILITY.md)
to compare repository policy, runtime credentials, releases, and caller behavior.

## Verified outcomes and concurrency

`merged` is emitted only after fetching the remote target and verifying both
the evaluated source and target-base ancestry. Main-only changes are retained.
There are at most three push attempts (the initial attempt plus two retries)
when other writers advance the target. No target force push is used.

Outputs `reason`, `source_sha`, and `target_sha` supplement the existing result,
PR, and issue outputs. Reasons are `already-contained`, `merge-completed`,
`merge-conflict`, `policy-blocked`, `concurrent-sync-completed`,
`concurrent-update-exhausted`, `invalid-configuration`, `authentication-failed`,
`remote-access-failed`, `git-operation-failed`, and `api-operation-failed`.
Unexpected escalation failures fail the job, retaining the original sync reason
in the summary and the failing operation's diagnostic in the log.

`fail_on_human_intervention: "false"` permits a green job but never changes
`human-intervention-required` into `merged`. The summary explicitly identifies
incomplete synchronization and a manual compare link. Approved runtime authority
for direct merges must cover every applicable rule; the action changes no policy.

Use one branch-pair concurrency owner across push and dispatch, with
`cancel-in-progress: false`. Pending runs can coalesce; execution fetches the latest
source tip. Composite callers own their lock; reusable-workflow callers must not
reuse the called workflow's lock group (which could deadlock).

## Escalation profiles

`fallback_mode: pr-and-issue` is the unchanged default: incomplete sync attempts
both a fallback PR and an issue; unexpected issue/API failures remain failures.
Repositories with Issues disabled can explicitly select:

```yaml
with:
  fallback_mode: pr-only
```

PR-only creates/updates the fallback PR but makes no issue API calls and creates
no issue-only labels. The summary explicitly records intentional issue omission.
It requires a real fallback PR: denied or unsuccessful PR creation still reports
`failed / api-operation-failed`, even if failure-on-intervention is disabled.
A completed fallback still reports incomplete synchronization, never `merged`.
There is no automatic profile switch when Issues are disabled or an API fails.
`issue_labels` and `escalation_mentions` apply only to the default profile.

The reusable adapter exposes the same input; vendored bundles include it in the
action definition. Use a reviewed release containing this input: older action
revisions may ignore it and still require Issues. The checker accepts
`--fallback-mode pr-only` for a proposed installation, verifies revision support,
and does not rewrite the caller. Configure and review the caller separately.
PR-only callers need contents/PR write grants, not an Issues write grant.

## Features

- **Automatic triggers**: Runs on every push to source branch or manual dispatch
- **Clean merges**: Direct push to target branch when no conflicts exist
- **Conflict handling**: Opens or updates fallback PR and fallback issue artifacts for manual resolution
- **Idempotent**: Skips sync if source is already in target (no unnecessary merges)
- **Safer token policy**: Sync operations prefer the configured PAT and fall back to `github.token`
- **Policy-compliant fallback titles**: Fallback PR titles include a Jira key (derived or override)
- **Customizable**: Configure branches, labels, reviewers, and commit identity

## Reusable workflow adapter

The reusable workflow `.github/workflows/sync-branches.yml` delegates to the
published composite at `@actions-v1`; it does not load an action from the consumer
checkout. Publish this composite implementation through the existing action
release process **before deploying the adapter**. The major tag must resolve to
that release. Adapter/reference tests guard the configured release channel;
an approved canary must record and verify the actual resolved SHA.

The adapter exposes canonical `sync_result`, `reason`, `source_sha`, `target_sha`,
`pr_number`, and `issue_number`. Legacy `result` maps human intervention to
`pr-opened`; this legacy label is not proof that PR creation succeeded. Default
failure-on-intervention remains true. Prefer `sync_result` and actual PR outputs.
See the [pinned-canary rollout and rollback checklist](ROLLOUT.md).

## Consumption Modes

This automation is intentionally distributed in two modes so internal (`rdk-e`) and OSS (`rdkcentral`) repositories can consume the same behavior using different delivery models.

## Workflow Placement Rule

Always install the workflow YAML at:
- `.github/workflows/sync-develop-to-main.yml`

Do not place the workflow file under `.github/actions/`.
GitHub only auto-discovers workflow files in `.github/workflows/`.

Naming note:
- The reusable action metadata file must remain `action.yml` inside `actions/sync-branches/`.
- `sync-develop-to-main.yml` is the consumer workflow filename under `.github/workflows/`.

### Mode A: By Reference (RDK-E/Internal)

How it works:
- Consumer workflow references the shared action directly: `uses: rdk-e/middleware-tooling/actions/sync-branches@actions-v1`.
- The workflow file lives in the consumer repo, while action logic is executed from the shared release tag.

Why this mode exists:
- Centralized ownership and rollout from one repository.
- No vendored action files in consumer repositories.
- Best fit for internal repositories that can access `rdk-e` and internal runners.

Tradeoffs:
- Requires cross-repository access to `rdk-e/middleware-tooling` (the repository must be internal so internal and private repos can both use it).
- Behavior follows the moved major tag (`actions-v1`) release lifecycle.

### Mode B: Install Mode (OSS/Vendored)

How it works:
- Installer/wrapper copies managed files into the consumer repository.
- Consumer workflow calls the local action path: `uses: ./.github/actions/sync-branches`.

Why this mode exists:
- Works when OSS repositories cannot consume private `rdk-e` references.
- Keeps automation self-contained and auditable in the target repository.
- Enables explicit, versioned upgrades via release bundle + lock file.

Tradeoffs:
- Consumer repositories carry managed automation files.
- Upgrades require running installer/wrapper and merging the resulting change.

## Mode A Quick Start (By Reference)

### 1. Copy The Consumer Template

Copy `actions/sync-branches/consumer-template.yml` into your consumer repo as `.github/workflows/sync-develop-to-main.yml`.

Placement check:
- Correct: `.github/workflows/sync-develop-to-main.yml`
- Incorrect: `.github/actions/sync-develop-to-main.yml`

The default template uses:
- `rdk-e/middleware-tooling/actions/sync-branches@actions-v1`
- `runs-on: comcast-ubuntu-latest`
- `source_branch: develop`
- `target_branch: main`

### 2. Optional: Add Token Secrets

For RDK-E closed-source repos, use `RDKE_GITHUB_TOKEN` as the standard secret.
The template also supports `SEMANTIC_RELEASE_TOKEN` as a fallback.

Token precedence in template workflows is:
1. `RDKE_GITHUB_TOKEN`
2. `SEMANTIC_RELEASE_TOKEN`
3. `github.token`

Required PAT scopes:
- `contents:write`
- `pull-requests:write`
- `issues:write`

Configure one of these secrets when pushes to the target branch or fallback PRs must trigger downstream Actions workflows. GitHub suppresses workflow runs caused by `GITHUB_TOKEN`; the fallback token keeps synchronization working but will not start those downstream checks.

### 3. Example Consumer Workflow

```yaml
name: Sync develop to main

on:
  push:
    branches: [develop]
  workflow_dispatch:

permissions:
  contents: write
  pull-requests: write

jobs:
  sync:
    runs-on: comcast-ubuntu-latest
    steps:
      - uses: rdk-e/middleware-tooling/actions/sync-branches@actions-v1
        with:
          source_branch: ${{ github.event.inputs.source_branch || 'develop' }}
          target_branch: ${{ github.event.inputs.target_branch || 'main' }}
          token: ${{ secrets.RDKE_GITHUB_TOKEN || secrets.SEMANTIC_RELEASE_TOKEN || github.token }}
```

### 4. Optional: Generate From Installer

You can generate a repo-specific workflow from `tools/install-workflow.sh`:

Default secret selection is automatic by target repo origin:
- `rdkcentral/*` repos: `SEMANTIC_RELEASE_TOKEN`
- other repos: `RDKE_GITHUB_TOKEN`
- `--secret-name` overrides either default

```bash
./tools/install-workflow.sh \
  --workflow sync-develop-to-main \
  --repo-dir ../firebolt-entos-apis \
  --source-branch develop \
  --target-branch main \
  --runner comcast-ubuntu-latest \
  --open-pr
```

This writes `.github/workflows/sync-develop-to-main.yml` in the target repo.

### 5. Single Command For Multiple RDK-E Consumer Repos

```bash
SCRIPT=./tools/install-workflow.sh
for repo in ../firebolt-entos-apis ../firebolt-players ../firebolt-entos-runtime-apis; do
  "$SCRIPT" --workflow sync-develop-to-main --repo-dir "$repo" --runner comcast-ubuntu-latest --open-pr
done
```

## Mode B Quick Start (Install Mode)

### Step by step: install into an OSS repo

Run everything from a clone of `middleware-tooling`. The target repo is a normal clone of the OSS repo (for example `rdkcentral/firebolt-cpp-client`), with `origin` pointing at a remote you can push a branch to (the upstream or your fork).

1. **Get a bundle.** Either download the release assets (`sync-branches-<version>.tar.gz`) or build one locally:
   ```bash
   bash actions/sync-branches/release/package-action.sh --version 1.0.0-local
   # -> actions/sync-branches/dist/sync-branches-1.0.0-local.tar.gz
   ```
2. **Prepare the target clone** with a clean working tree, `develop` checked out and up to date, and `gh auth login` done.
3. **Dry run** (changes nothing):
   ```bash
   ./tools/onboard-oss-sync.sh onboard \
     --repo-dir ~/src/firebolt-cpp-client \
     --bundle actions/sync-branches/dist/sync-branches-1.0.0-local.tar.gz \
     --dry-run
   ```
4. **Run it for real.** Add `--force` if the repo already has a `sync-develop-to-main.yml`, because an existing unmanaged workflow counts as drift. Add `--pr-title` if the repo requires a ticket key in PR titles.
   ```bash
   ./tools/onboard-oss-sync.sh onboard \
     --repo-dir ~/src/firebolt-cpp-client \
     --bundle actions/sync-branches/dist/sync-branches-1.0.0-local.tar.gz \
     --secret-name SEMANTIC_RELEASE_TOKEN \
     --pr-title "RDKEMW-XXXXX: add develop-to-main sync automation" \
     --force
   ```
   This creates a branch from the default branch, writes the managed files, commits, pushes the branch to `origin` and opens a PR. Use `--no-pr` to stop after the local commit.
5. **Review and merge the PR into `develop`.** The first push to `develop` runs the workflow. Check the run summary for `merged` or `skipped`.
6. **Confirm the secret.** `SEMANTIC_RELEASE_TOKEN` must exist in the repo and be able to bypass the target-branch ruleset. Otherwise the run opens a fallback PR and issue instead of merging.

To check status or upgrade later, use `onboard-oss-sync.sh status` or `update` with the same options and a newer bundle.

The sections below describe the lower-level installer commands.

For OSS repositories that cannot directly consume private reusable actions, use the bundle installer flow:

The bundle installer renders the workflow to use the local action path:

- `uses: ./.github/actions/sync-branches`

Important:
- The workflow file still belongs in `.github/workflows/`.
- Only the reusable action implementation lives in `.github/actions/sync-branches/`.

1. Download release assets from `middleware-tooling`:
- `sync-branches-<version>.tar.gz`
- `sync-branches-<version>.manifest.yaml`
- `sync-branches-<version>.sha256`

2. Install into the OSS repo:

```bash
./tools/install-automation-bundle.sh install \
  --repo-dir /path/to/oss-repo \
  --bundle /path/to/sync-branches-<version>.tar.gz
```

For `rdkcentral/*` repos, use `SEMANTIC_RELEASE_TOKEN` as the secret name (unless your bundle manifest specifies another default).
Configure this secret if target-branch pushes and fallback PRs must trigger downstream Actions workflows; the `github.token` fallback does not trigger those workflows.

3. Check current state:

```bash
./tools/install-automation-bundle.sh status \
  --repo-dir /path/to/oss-repo \
  --bundle /path/to/sync-branches-<version>.tar.gz
```

4. Update to a newer bundle:

```bash
./tools/install-automation-bundle.sh update \
  --repo-dir /path/to/oss-repo \
  --bundle /path/to/sync-branches-<new-version>.tar.gz
```

5. Optional: One-command OSS onboarding wrapper (install/update + branch + commit + PR):

```bash
./tools/onboard-oss-sync.sh onboard \
  --repo-dir /path/to/oss-repo \
  --bundle /path/to/sync-branches-<version>.tar.gz
```

Managed files:
- `.github/actions/sync-branches/`
- `.github/workflows/sync-develop-to-main.yml`
- `.github/automation-install.lock.json`

Drift policy:
- Managed file drift is blocked by default.
- Use `--force` to overwrite managed drift.

### Token secret override

The OSS workflow reads `secrets[vars.SYNC_TOKEN_SECRET || '<default>']`. The default is `SEMANTIC_RELEASE_TOKEN` (or the value passed to `--secret-name`). Set the repository or organization Actions variable `SYNC_TOKEN_SECRET` to another secret's name to switch tokens without editing the workflow. Store the name only, never a value. The run summary records the name that was requested.

## OSS Installer: Dependencies and Tests

Installer entry points: `tools/install-automation-bundle.sh` (install/update/status) and `tools/onboard-oss-sync.sh` (adds branch, commit and PR). The compatibility checker is `tools/check-sync-compatibility.py`.

### Dependencies

| Tool | Needed for |
| --- | --- |
| `bash`, `tar`, `sha256sum`, `mktemp` | Installer, bundle packaging and tests |
| `git` | Installer and tests (temporary repos and commits) |
| `python3` | YAML/JSON handling in the installer and the Python tests |
| PyYAML `>=6.0.2,<7` | Python tests and checker (`python3 -m pip install -r tools/requirements-sync-compatibility.txt`) |
| `gh` (authenticated with `gh auth login`) | Real onboarding runs that open PRs and read repo settings. Tests stub it and need no credentials |
| Node.js and npm | Release pipeline only (`actions/sync-branches/release/`), not the tests |

### Running the tests

From the repository root:

```bash
python3 -m unittest discover -s tools -p 'test_sync_*.py'   # checker, engine, distribution
bash tools/test-install-automation-bundle.sh                # installer
bash tools/test-onboard-oss-sync.sh                         # onboarding wrapper
```

- Run a single file with `python3 -m unittest tools/test_sync_engine.py -v`.
- The distribution tests build a bundle in `actions/sync-branches/dist/`; delete it afterwards.
- CI runs the same suites from `.github/workflows/installer-tests.yml`.

## Release Then Onboard Consumers

For fastest rollout, use this order:

1. Run `.github/workflows/release-actions.yml` on `main` to publish `actions-vX.Y.Z`.
2. Confirm the floating major tag (`actions-v1`) moved to the new release.
3. Choose consumption mode per repo:
  - Mode A (RDK-E): install consumer workflow pinned to `@actions-v1`.
  - Mode B (OSS): install or update managed bundle files.
4. In each consumer repo, ensure permissions include `contents: write`, `pull-requests: write`, and `issues: write`.
5. Trigger `workflow_dispatch` once to validate token and branch settings.

## Usage Examples (Mode A By Reference)

### Example 1: Simple develop -> main sync

```yaml
jobs:
  sync:
    runs-on: comcast-ubuntu-latest
    steps:
      - uses: rdk-e/middleware-tooling/actions/sync-branches@actions-v1
        with:
          token: ${{ github.token }}
```

### Example 2: Custom branches with token

```yaml
jobs:
  sync:
    runs-on: comcast-ubuntu-latest
    steps:
      - uses: rdk-e/middleware-tooling/actions/sync-branches@actions-v1
        with:
          source_branch: staging
          target_branch: production
          token: ${{ secrets.MY_PAT }}
```

### Example 3: Custom PR behavior

```yaml
jobs:
  sync:
    runs-on: comcast-ubuntu-latest
    steps:
      - uses: rdk-e/middleware-tooling/actions/sync-branches@actions-v1
        with:
          assign_reviewers: "@platform-team,@devops-team"
          pr_labels: "auto-merge,requires-review"
          git_user_name: "Release Bot"
          git_user_email: "releases@company.com"
          token: ${{ secrets.RDKE_GITHUB_TOKEN }}
```

## Inputs

| Input | Default | Description |
|-------|---------|-------------|
| `source_branch` | `develop` | Branch to sync from |
| `target_branch` | `main` | Branch to sync to |
| `git_user_name` | `github-actions[bot]` | Committer name for merge commits |
| `git_user_email` | `github-actions[bot]@users.noreply.github.com` | Committer email |
| `pr_branch_prefix` | `auto-sync` | Prefix for fallback PR branches |
| `fallback_mode` | `pr-and-issue` | `pr-and-issue` or explicit `pr-only`; PR-only requires a real fallback PR and omits issue escalation |
| `assign_reviewers` | `` | Comma-separated team/user handles for PR assignment |
| `fallback_pr_jira_key` | `` | Optional Jira key override for fallback PR title (e.g. `RDKEMW-12345`) |
| `pr_labels` | `auto-sync,needs-manual-merge` | Comma-separated labels for fallback PR |
| `issue_labels` | `auto-sync,needs-manual-merge,needs-human-attention` | Comma-separated labels for fallback issue |
| `escalation_mentions` | `` | Optional mentions added to fallback issue body |
| `notification_webhook_url` | `` | Optional webhook URL for notifications (Slack-compatible incoming webhook) |
| `notification_on` | `human-intervention-required` | When to notify: `never`, `human-intervention-required`, or `all` |
| `fail_on_human_intervention` | `true` | If `true`, action exits non-zero when manual intervention is required. If `false`, action returns success and sets `result=human-intervention-required`. |

`result` output can be one of:
- `merged`
- `skipped`
- `human-intervention-required`
- `failed`

## Token Input

| Input | Required | Description |
|--------|----------|-------------|
| `token` | No | Auth token for push/PR operations. Falls back to `github.token` if not provided by caller workflow. |

## Behavior

### Success Case: No Conflicts
```
push to develop
    ↓
workflow runs
    ↓
merge-base check: develop NOT in main ✓
    ↓
attempt merge: success ✓
    ↓
direct push to main: success ✓
    ↓
✅ main updated, no PR created

```

### Example 4: Optional Slack/Webhook notifications

```yaml
jobs:
  sync:
    runs-on: comcast-ubuntu-latest
    steps:
      - uses: rdk-e/middleware-tooling/actions/sync-branches@actions-v1
        with:
          source_branch: develop
          target_branch: main
          token: ${{ github.token }}
          notification_webhook_url: ${{ secrets.SYNC_ALERT_WEBHOOK_URL }}
          notification_on: human-intervention-required
```

Notes:
- The webhook payload is JSON: `{ "text": "..." }`, which works with Slack Incoming Webhooks and many webhook relays.
- If `notification_webhook_url` is not set, no notification is sent.
- Notification delivery is best-effort and non-blocking: webhook failures emit a warning but do not fail the sync workflow.
### Fallback Case: Conflict or Protected Branch
```
push to develop
    ↓
workflow runs
    ↓
merge-base check: develop NOT in main ✓
    ↓
attempt merge: CONFLICT ✗ (or direct push fails due to protection)
    ↓
create branch: auto-sync/develop-to-main
    ↓
open/update PR with labels & reviewers
  ↓
open/update issue with compare link + run link
    ↓
⚠️  Human intervention required via PR/issue artifacts
```

The fallback issue contains:
- Snapshot source commit SHA used for the fallback branch
- Fallback branch name to merge from
- Compare, run, and one-click PR links
- A manual merge checklist for responders

When GitHub policy blocks PR creation by Actions token, the workflow also writes
an explicit warning and one-click PR URL to the job summary for faster manual recovery.

By default this path fails the action (`result=human-intervention-required` + non-zero exit).
Set `fail_on_human_intervention: false` in the consumer workflow if you want a non-blocking run while still creating escalation artifacts.

### Idempotent Case: Already Synced
```
push to develop (but develop already in main)
    ↓
workflow runs
    ↓
merge-base check: develop IS in main ✓
    ↓
✅ Skip sync (nothing to do)
```

## Token Scope Reference

For branch-protected targets, use a fine-grained PAT with:

```
Permissions:
  - Contents: Read & write
  - Pull requests: Read & write

Repository access:
  - All repositories (or specific repo)
```

[Create fine-grained PAT](https://github.com/settings/personal-access-tokens/new)

## Troubleshooting

**Q: The run says source or target branch does not exist. What should I do?**
- For `workflow_dispatch`, verify the exact `source_branch` and `target_branch` inputs.
- For push-triggered runs, the branch may have been renamed/deleted after the event fired.
- List remote branches with:

```bash
gh api repos/<owner>/<repo>/branches --jq '.[].name'
```

**Q: How do I test this locally with act?**
- Run act against the workflow file under `.github/workflows/` (not `.github/actions/`):

```bash
GITHUB_TOKEN="$(gh auth token)" act workflow_dispatch \
  -W .github/workflows/sync-develop-to-main.yml \
  -P comcast-ubuntu-latest=ghcr.io/catthehacker/ubuntu:act-latest \
  --input source_branch=develop \
  --input target_branch=main
```

- If the run fails with `gh: command not found` during fallback PR/issue steps, use an act runner image that includes the GitHub CLI, or treat local testing as partial and validate fallback artifact creation in GitHub-hosted runners.

**Q: Workflow runs but push fails to protected branch**
- Ensure your token has `contents:write`, `pull-requests:write`, and `issues:write`
- If you are using the template, verify `RDKE_GITHUB_TOKEN` exists (or `SEMANTIC_RELEASE_TOKEN` as fallback)
- Confirm the workflow expression is `secrets.RDKE_GITHUB_TOKEN || secrets.SEMANTIC_RELEASE_TOKEN || github.token`

**Q: PR opens but I don't want it**
- If it's just checking feature, use `workflow_dispatch` instead of automatic trigger
- Adjust branch protection rules if conflicts are expected

**Q: Why did an issue open even when a fallback PR exists?**
- The action always upserts a fallback issue on human-intervention runs for consistent triage tracking.
- The issue body includes compare and run links plus current PR status.

**Q: I need to sync multiple branch pairs**
- Create separate workflow files, each calling sync-branches with different `source_branch`/`target_branch`
- Or use a matrix job in your calling workflow

## File Location

This integration guide is stored in `actions/sync-branches/` for easy discovery.

The composite action is at `actions/sync-branches/action.yml`.

Versioned releases are published from `actions-vX.Y.Z` tags and include the action surface (`action.yml`, `consumer-template.yml`, `consumer-template-oss.yml`, `README.md`, `CHANGELOG.md`, and `scripts/`).

---

**Integration Branch**: `feat/reusable-sync-automation`

For the latest stable version, check the main branch or GitHub Releases.
