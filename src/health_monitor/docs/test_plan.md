Test	on_message() calls	Expected check()
in range	10	0
too low	7	1
too high	13	2
no messages	0	1
at min	8	0
at max	12	0
resets after check	10 → check → check	0, then 1
