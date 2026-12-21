# Prototype acceptance plan

The operator commands a simulated process using two isolated analog inputs. No real actuator is part of the design. A serial stall can delay updates. The output has no independent physical safety path.

| ID | Requirement | Verification | Bench status |
|---|---|---|---|
| R1 | Start disarmed | Hold demand high through reset and scope PA6 | Pending |
| R2 | Arm only on A | Send A with PA1 low and observe increasing PWM | Pending |
| R3 | Reject unsafe readings | Inject limit 3500 or a failed scan and check zero duty | Pending |
| R4 | Require explicit recovery | R at 3100 cannot clear. R at 2999 clears without restarting | Pending |
| R5 | Stop on X | Send X while armed and observe zero duty | Pending |

Check raw inputs with project 14 and PWM with project 10. Capture at least 100 CSV rows. Sequence counts scans from zero. Duty is in thousandths. Demand is filtered while the limit uses the latest raw reading. A failed scan emits −1 and halts after disabling output.

Record the commit, board revision, supply, traces and operator. Retain failing traces with a reproduction sequence. Regression-test all five requirements. Restore the previous known bench image using ST-LINK if a regression appears. Do not release to machinery.
