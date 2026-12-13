# Release performance (2026-12-14)

Single local x64 Release sample; not a sustained idle or leak benchmark. Input-idle startup: 521.3 ms (does not measure first completed device discovery). Working set: 62.29 MiB. Private bytes: 39.56 MiB. Threads: 23. Handles: 824. CPU: 0.156% of one core across 10.01 seconds. EXE: 432640 bytes. ZIP before final document update: 209939 bytes. GDI objects: not measured.

Memory and CPU targets are not met in this sample. Windows Runtime discovery initializes system thread pools and COM infrastructure; attribution requires profiling before claiming this explains all overhead. No rendering loop is installed. Future optimization must measure sustained idle across several poll cycles, allocations, handle growth and first-frame latency. No leak-free or startup-complete claim is made.
