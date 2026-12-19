# Light feedback and ordinary 3D contact

Static scope only. Neither path is enabled.

- **Keep both authored requests.** A failed Special requests Light for 300 ms on the acting body's actual controller, then sends the local HUD notification with current PlayerInfo. Eligible HUD panels can request Light for 200 ms on that payload controller. Light is 25% on each motor. If both requests reach the same endpoint, the original later request replaces the earlier timer; it does not stack or extend it. Actual endpoint identity matters, and a failed transport does not prevent the HUD event.
- **Match the timer owner, not just the duration.** The original ordinary controller issues both accepted requests and renews or stops output from its fixed input step; Steam instead records the request for the input pump. Xbox SDL can replace the timer for identical motor strengths without another command. This is compatible with replacement as a rule, not proof of equivalent cadence or physical output. Do not copy the original bridge's duration-zero argument across backends or add a second controller poll.
- **Read the existing mutable 3D contact lane.** Both body solvers can replace horizontal components while leaving the vertical value intact; camera correction lives separately. On a proven ordinary 3D landing with the same candidate and floor, the existing signed contact value is enough for the clock. Observe real later clears from the actor. Spawn collision can write a different value, and 2D, unequal second passes and unproven cache reuse are excluded. No additional physics probe is warranted.

Original notes only. No builds, tests, assets or recovered source.
