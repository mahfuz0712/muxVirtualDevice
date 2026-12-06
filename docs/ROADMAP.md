# MUX Virtual Device — Engineering Roadmap

## M0.1 — GUI and image inspection (included)
- Qt6 shell
- File picker
- Preliminary boot image magic inspection
- Size and SHA-256

## M0.2 — Format-aware image analysis
- Identify Android boot header versions correctly
- Parse boot, vendor_boot and recovery-specific packaging
- Detect appended DTB/DTBO where applicable
- Extract metadata without modifying source image
- Add test fixtures and parser unit tests

## M0.3 — TB-X505X platform feasibility
- Audit exact TB-X505X device tree and branch
- Audit kernel source/config and DTB
- Determine boot protocol and required Qualcomm platform devices
- Identify display, storage, interrupt controller, timer, USB and input dependencies
- Evaluate existing emulators and their actual board support
- Publish a go/no-go report before promising full boot

## M0.4 — Backend prototype
- Choose backend based on demonstrated platform support
- Boot a minimal compatible kernel before attempting recovery
- Capture serial/early console output
- No fake success states

## M0.5 — Virtual display and input
- 1280x800 landscape output
- Mouse/touch mapping
- Keyboard input
- Reset and stop controls

## M1.0 — Recovery image execution
- Boot actual user-selected recovery image
- Render actual recovery UI
- Report unsupported peripherals honestly
- Add reproducible test cases

## Acceptance rule
A milestone is complete only when its tests and evidence are documented. A UI mockup, parser result, or kernel compile is not evidence that the recovery image boots.
