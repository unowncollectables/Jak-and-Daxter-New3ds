Add median and p95 completed-loop intervals to the existing ordinary
120-sample timing line. Intervals are collected in RAM and sorted once
per window. Scene changes and pauses clear the window. No extra log
events, SD flushes, or network. Report these as frame-loop timing, not
a measurement of distinct-animation presentation. Sanitized host
contract and ARM build passed. Measure on the exact final CIA later.
