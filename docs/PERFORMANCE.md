# Release performance (2026-12-14)

Single local x64 Release sample; not a sustained idle or leak benchmark. Input-idle startup: 521.3 ms (does not measure first completed device discovery). Working set: 62.29 MiB. Private bytes: 39.56 MiB. Threads: 23. Handles: 824. CPU: 0.156% of one core across 10.01 seconds. EXE: 432640 bytes. ZIP before final document update: 209939 bytes. GDI objects: not measured.

Memory and CPU targets are not met in this sample. Windows Runtime discovery initializes system thread pools and COM infrastructure; attribution requires profiling before claiming this explains all overhead. No rendering loop is installed. Future optimization must measure sustained idle across several poll cycles, allocations, handle growth and first-frame latency. No leak-free or startup-complete claim is made.

## Adaptive layout sample
2026-12-14 Release x64, two live devices. Working set 48,205,824 bytes (45.97 MiB), private bytes 33,644,544 (32.09 MiB), threads 20, handles 799; CPU 0.0% of one core in a five-second dimmed sample. Before layout: working set 48,078,848, private 32,935,936, threads 18, handles 797. Short samples are not leak or sustained CPU proof; memory target remains unmet. No new animation thread. See layout-verification.json for exact pixel/DIP/alpha measurements. Startup was not remeasured in this pass.

Final executable: 648192 bytes; portable ZIP before this final documentation note: 402558 bytes. Live interrupted-collapse restore passed. Screenshots were inspected for compact and pill output.
Transparent DC renderer sample: working set 30,994,432 bytes, private bytes 8,699,904, 277 handles, 13 threads. This is a single sample, not a sustained benchmark or guarantee.
General features Release sample (10 seconds each): visible working set 28,639,232 bytes, private 8,232,960; hidden manually through the same visibility shutdown path working set 28,884,992, private 9,355,264. Both 270 handles, 10 threads, sampled 0.0% one-core CPU. Hidden fixture auto-hide is tested separately; no physical no-device benchmark was performed. Short samples exclude sustained discovery/poll cost and are not a zero-CPU guarantee. Details: general-performance.json.
