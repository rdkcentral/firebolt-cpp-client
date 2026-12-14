# Pinned-canary rollout and rollback

Implementation and local tests are not deployment approval. Neither publishing
a release nor changing these consumers is performed by the compatibility checker.

For the owner's private flowline real-main experiment, follow the separate
[staged canary runbook](FLOWLINE-CANARY.md), starting with its manual-only
old-action control rather than enabling continuous push sync.

## Prerequisites

- Approve a release containing the verified sync engine, adapter, and bundle.
- Publish through the existing manual release workflow, record the immutable
  release SHA, and verify `actions-v1` resolves to that release before deploying
  the reusable adapter. Its published composite reference must not lag the engine.
- For each consumer, obtain owner/administrator approval for the intended PAT/App
  principal and its narrowly scoped repository access. Do not copy secret values
  into a report. Verify expiration, contents/workflow-file permissions where needed,
  PR/issue permissions, runner access, action sharing, and downstream event behavior.
- Administrators must check **all** inherited rulesets and legacy protections,
  including PR-only, linear-history, signed-commit, and required-workflow rules.
  An approved exception for one rule is not an exception for the others.
- If approval or mandatory evidence is missing, record unattended compatibility
  as blocked/unknown. Do not automatically change rules, approve PRs, or substitute
  squash/rebase for history-preserving merging.

## Repository-specific canaries

| Consumer | Prior reference observed | Required attention before canary |
|---|---|---|
| `rdk-e/entos-appmanagers` | `actions-v1` resolved to `c56cb6dc9fa9b6927a393a66616e2da456acc9ba` | Confirm current PAT principal and each applicable bypass; remove reliance on green job color because failure-on-intervention is disabled. |
| `rdk-e/rdk-window-manager-extensions` | `actions-v1.0.1` at `6c633962f32326a3c9815f4c80bb0958694e8e99` | Obtain administrator visibility and an explicitly authorized runtime identity; push currently selects `github.token` in the observed caller. |

1. Save a fresh checker report and comparison immediately before rollout. Record
   unknown findings and their administrator disposition; do not convert them
   silently to passes.
2. Obtain approval for a workflow PR pinning the new action by immutable SHA.
   Keep source `develop`, target `main`, and one event-independent branch-pair
   concurrency owner with cancellation disabled.
3. Before each canary, record the source SHA and main base SHA through GitHub's
   branch API. After a normal develop push completes, verify both SHAs are ancestors
   of remote main. A compare from each recorded SHA to main must have `behind_by: 0`.
4. Require canonical `result=merged` or a verified `skipped`, matching SHA outputs
   and summary. A PR/issue, green job, or `human-intervention-required` is not a
   passing unattended-sync canary.
5. In an approved test change, add a main-only change plus a nonconflicting develop
   update; verify main-only content and both histories survive.
6. Exercise a small approved burst of develop pushes and manual/push overlap.
   Verify latest normal source ancestry reaches main, active mutation is not
   canceled, retries are bounded, and target-only intervening commits survive.
7. Check required downstream checks/releases actually started under the selected
   credential. A `GITHUB_TOKEN` fallback is not equivalent to PAT/App event propagation.
8. Use a disposable test repository for deliberate conflict/permission-denial
   scenarios. Verify explicit incomplete-sync summaries, retained human resolution
   commits, actionable compare links, and truthful failure controls. Do not weaken
   production governance to manufacture a passing test.

## Acceptance evidence

Record release/ref and resolved SHA, repository, runtime identity confidence,
observation time, source/base/verified-target SHAs, run URLs, canonical outcome
and reason, downstream run URLs when required, and unresolved administrator checks.
Do not record tokens or secret contents.

## Rollback

- Restore the previously approved immutable workflow/action reference through the
  normal reviewed workflow change; pin a formerly floating tag to the recorded
  prior SHA if necessary. For vendored consumers, use the previous verified bundle
  and existing managed-drift policy.
- Do not reset or force-push main, delete retained human resolution branches, or
  rewrite source history.
- Have administrators revoke or amend any canary credential/exception separately
  if appropriate. The automation must not grant or revoke its own privileges.
- Re-run read-only assessment and record the rollback result. Keep incomplete
  synchronization visible rather than making failures green.
