# Native Training walk and idle

Apply after the [native Training ground checkpoint](../native-training-ground/README.md). This presentation-only patch caches the original walk and idle clips and selects between them using the live player position. It does not replace movement, collision, or input.

Verified on December 15, 2026 in Azahar. A fresh New Game reached grounded Geyser Rock, Jak's authored walk appeared in response to Circle Pad input, and he returned to idle on release. The cold run's 3DSX SHA-256 was `fc049bd89c368d307a0995c84d8d58db0fc7b406f1b6dad35a0e88ad6fa0eb2e`.

This verifies the walk-to-idle sequence, not all Training collision, crate interactions, or New 3DS performance. This source checkpoint does not change the current installer or builder output.
