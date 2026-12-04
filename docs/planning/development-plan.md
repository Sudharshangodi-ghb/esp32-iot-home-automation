# Development Plan

## 1. Working model

- Contributor model: single contributor.
- Delivery model: incremental embedded prototype development.
- Planning board: GitHub Projects.
- Work items: GitHub Issues.
- Status flow: Backlog -> Ready -> Todo -> In Progress -> In Review -> Done.
- Proposed iteration duration: 2 weeks.
- A task is Done only after its acceptance criteria and verification evidence are complete.

## 2. Initial two-week sprint proposal

**Sprint 01:** 7 December 2026 to 20 December 2026  
**Sprint goal:** Establish the requirements baseline and architecture for the ESP32 home-automation prototype.

| Issue | Work item | Sprint 01 intent |
|---|---|---|
| #1 | Define system requirements and acceptance criteria | Review and baseline requirements |
| #2 | Create system and detailed architecture documentation | Complete architecture diagrams and interface definitions |

Issue #1 is already marked In Progress on the Project board. Issue #2 is the next planned item. Do not close either issue until the documentation has been reviewed against its acceptance criteria.

## 3. Proposed subsequent work packages

| Package | Main work | Issues |
|---|---|---|
| Hardware design | Pin map, interface and power validation | #3, #4 |
| Zephyr foundation | Board bring-up, sensor drivers, concurrency | #5, #6, #7 |
| Connectivity | Wi-Fi and MQTT | #8, #9 |
| Automation | Relay control, rules, persistence and diagnostics | #10, #11, #12 |
| Verification | Integration and system verification | #13 |

These are work packages, not committed sprint allocations. Re-estimate each sprint based on actual availability, test results and dependencies.

## 4. Sprint planning rules

- Select work only when prerequisites and acceptance criteria are understood.
- Keep work-in-progress low; for a single contributor, normally work on one major implementation issue at a time.
- Break issues down if an item cannot be completed and verified within a sprint.
- Reassess unfinished items during sprint review and move them to a future iteration deliberately.
- Record decisions, test output and hardware findings in the repository.
