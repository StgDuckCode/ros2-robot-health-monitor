Fault	Typical real-world causes	Caught now?
messages stop	cable unplugged or damaged, sensor power loss, driver crash	✅ yes
rate drops	CPU overloaded, Wi-Fi/network congestion, USB bandwidth limits	✅ only below min
values frozen	driver hung and re-sending its last reading, firmware bug	❌ no
noisy values	reflective or glass surfaces, dust on the lens, sunlight, vibration	❌ no
out-of-range values	sensor blocked or covered, dirty or damaged, misconfigured	❌ no

Test	on_message() calls	Expected check()
in range	10	0
too low	7	1
too high	13	2
no messages	0	1
at min	8	0
at max	12	0
resets after check	10 → check → check	0, then 1
