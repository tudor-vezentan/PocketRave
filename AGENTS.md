# PocketRave development guide

- Preserve existing serial control IDs and Mixxx mappings unless explicitly changing the protocol.
- Keep hardware experiments separate until tested.
- Do not claim physical tests were run in a software-only environment.
- Prefer small, reviewable commits and document pin/protocol changes.
- Avoid blocking delays in integrated firmware where encoder responsiveness matters.
- Use Python 3.12 and software/requirements.txt for prototype dependencies.
- Never commit credentials, local configuration secrets, music files or personal recordings.
- Prioritize usability and essential DJ controls over experimental effects. Keep the enclosure compact and retain at least four distinct sensor types.
- The delivered hardware inventory is confirmed in [hardware/inventory.md](hardware/inventory.md). Keep pin and control assignments provisional until independent and simultaneous module tests establish resource usage.
- Implement and physically validate one feature at a time using independent sketches under `firmware/tests/`. Wait for the owner's confirmation before moving to the next hardware experiment. Preserve the owner-validated Deck 1 IR Drop Freeze implementation as a working baseline.
- Do not modify the main firmware yet. Verify module datasheets and voltages, provide pin-by-pin wiring tables, disconnections and expected Serial Monitor output, and document physical results after owner confirmation.
- Communicate in Romanian, with explicit step-by-step physical testing instructions, including exact Mixxx menu paths and settings. Keep source code and repository documentation in English.
- Do not commit or push changes until the project owner confirms that they work.
- Preferred IR effect: Progressive Slip Roll, default 1/2 beat, configurable starting size, minimum 1/8 beat. LDR, OLED, RGB and motion-tolerant Air Echo testing is owner-validated. The CD74HC4067 three-potentiometer, PCF8575 sixteen-input, TTP229 sixteen-pad multikey, four KY-040 encoder, three HW-233 slider and dual OLED functional bench tests passed. The owner deferred the 25-pixel WS2812B strip test until secure connections are available and requested preliminary [controller layout and control allocation](docs/controller-layout.md). Combined testing and final platform/pin decisions remain pending.
