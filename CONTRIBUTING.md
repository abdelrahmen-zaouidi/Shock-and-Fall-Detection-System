# Contributing

Thank you for improving this project. Keep changes conservative, traceable, and aligned with the embedded safety context.

## Development Principles

- Preserve existing Proteus simulation behavior unless a change is explicitly documented.
- Keep firmware deterministic and easy to review.
- Avoid hardcoded credentials, local machine paths, and private files.
- Prefer small pull requests with one clear purpose.
- Update documentation when changing wiring, thresholds, firmware behavior, or build tooling.

## Branch Strategy

Use short-lived branches from `main`:

```text
docs/readme-professionalization
fix/firmware-alert-hold
chore/arduino-ci
refactor/portable-firmware
```

## Commit Convention

Use lightweight conventional commits:

```text
docs: improve setup guide
fix: latch alert for minimum hold time
chore: add arduino compile workflow
refactor: isolate sensor conversion helpers
security: ignore local generated artifacts
```

## Local Validation

Compile the portable firmware before submitting:

```bash
arduino-cli compile --fqbn arduino:avr:nano firmware/arduino-nano-adxl335
```

If you modify Proteus assets, document:

- Proteus version,
- changed schematic or PCB files,
- simulation result,
- generated files intentionally included.

## Pull Request Checklist

- The change preserves existing behavior or explains why behavior changed.
- Firmware compiles with Arduino CLI when portable firmware is touched.
- Documentation is updated.
- No credentials, local paths, or generated logs are committed.
- Risks and rollback plan are described in the pull request.
