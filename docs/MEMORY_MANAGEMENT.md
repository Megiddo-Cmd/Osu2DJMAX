# Memory Management

The PC parser owns full `.osu` text buffers and bounded chart structures. The OSZ
loader stores a central-directory index and extracts entries to disk. PSP targets
should stream ZIP entries and video frames, keep fixed limits, track allocations,
and release all resources during shutdown.
