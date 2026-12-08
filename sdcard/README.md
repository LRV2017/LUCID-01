# LUCID SD card layout

The firmware reserves the following directories for future use:

- apps/ — app manifests and signed packages (planned)
- remotes/ — user-owned remote profiles
- captures/ — user-authorized captures
- scripts/ — bounded scripts (runtime not yet implemented)

Imported files are data only; LUCID will never execute imported remote files.
