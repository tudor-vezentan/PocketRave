# PocketRave development guide

- Preserve existing serial control IDs and Mixxx mappings unless explicitly changing the protocol.
- Keep hardware experiments separate until tested.
- Do not claim physical tests were run in a software-only environment.
- Prefer small, reviewable commits and document pin/protocol changes.
- Avoid blocking delays in integrated firmware where encoder responsiveness matters.
- Use Python 3.12 and software/requirements.txt for prototype dependencies.
- Never commit credentials, local configuration secrets, music files or personal recordings.
- Current next task: IR Drop Freeze on Deck 1; compare Slip Roll only after validating the normal loop.
