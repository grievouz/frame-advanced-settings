# Development builds

`bash scripts/build.sh` runs host tests and packages the Linux ARM64 application.
Dependencies are vendored and verified against `dependencies.lock.json`.

## Profiling

Build with `bash scripts/build.sh --tracy`, then install the generated package as usual.
Use the Tracy **0.15.0** desktop profiler. The client captures CPU zones on demand;
normal builds contain no Tracy client or listener. Instrumented builds listen only
on localhost, without discovery broadcasts or system-wide sampling.

Forward the profiler connection from your PC to the Frame:

```bash
ssh -N -L 8086:127.0.0.1:8086 steamos@frame
```

Connect Tracy to `127.0.0.1:8086`. Compare `Space drag and gravity`, `Playspace readback`,
`Tracking diagnostics`, `Dashboard rendering`, and `Dashboard texture upload`.
`VR loop work (ms)` excludes the intentional wait. These are CPU timings, not GPU timings.

## Allocator experiment

`bash scripts/build.sh --tracy --mimalloc` enables mimalloc only in the Linux app.
It is off by default. Compare against a Tracy build without `--mimalloc` on the same
Frame, using the same workload and logging settings; check both loop timings and
process memory. Host tests use the system allocator. Hardware performance is not
inferred from a successful build. Startup logs record the enabled build options.

## Static analysis and sanitizers

On Linux with Clang and clang-tidy installed:

```bash
cmake -S . -B build/diagnostics -G Ninja \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug \
  -DFRAME_BUILD_APP=ON -DBUILD_TESTING=ON \
  -DFRAME_ENABLE_SANITIZERS=ON -DFRAME_ENABLE_CLANG_TIDY=ON
cmake --build build/diagnostics --parallel 2
ctest --test-dir build/diagnostics --output-on-failure
```

CI runs the same checks with Clang 18. Sanitizers use the system allocator and are
for development only. Tests exercise platform-independent logic without a headset;
they do not validate live OpenVR tracking, rendering, or audio.
