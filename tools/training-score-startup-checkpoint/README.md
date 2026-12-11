# Training score startup retry experiment

An extra refill call alone didn't prevent the observed cold-load
dropout: the original bank produced 12 initial blocks and then stopped
after one native underrun. The missing-bank control remained silent.

This work-in-progress recovery preserves normal unload and real
underrun counting. It retries a matching original startup only once
after a short delay, only for the same active Training player. It
does not restart other scores or repeatedly replay failed banks.
The seven-case ROM-free ARM fixture passed; native sound is pending.
No change to speaker volume or to the bank itself is proposed.

Assemble the shim and use `arm-none-eabi-nm` for the hexadecimal
`startup_witness_underrun` offset. Pass it and the raw shim to
`test_score_startup.py` with Unicorn. The local image maker additionally
takes the `startup_after_frame` offset and validates its exact input.
No console release is included.
