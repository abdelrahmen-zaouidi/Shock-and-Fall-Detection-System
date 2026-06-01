# Repository Audit

## Scope

Audit performed on the public repository contents:

- Arduino/Proteus firmware source,
- Proteus simulation and PCB artifacts,
- academic report PDF,
- schematic and PCB images,
- repository metadata.

## Project Summary

The project is an academic/prototype elevator shock and fall detector using an Arduino Nano and ADXL335 accelerometer. It detects abnormal acceleration locally and activates a buzzer and LED.

## Health Score

| Area | Score | Notes |
| --- | ---: | --- |
| Security | 4/10 | No credentials found, but local/generated files were not excluded |
| Maintainability | 3/10 | Single sketch, no portable build path before this update |
| Professionalism | 2/10 | Missing README, license decision, contribution process, templates |
| Documentation | 4/10 | PDF exists, but repository-level guidance was missing |
| Deployment readiness | 1/10 | No repeatable build, release, or validation workflow |
| Scalability | 1/10 | Local alarm only, no event architecture |
| Reliability | 2/10 | Fixed thresholds, no calibration, limited fault handling |
| Code quality | 3/10 | Simple and readable, but Proteus-specific and not modular |

## Findings

### High

- Original firmware does not compile with standard Arduino CLI because it depends on Proteus-specific headers.
- Detection is based on fixed thresholds only.
- No calibration, hysteresis, filtering, or hardware fault handling exists in the original sketch.
- The academic report says alerts are held for 1.5 seconds, but the original sketch only delays for 100 ms.

### Medium

- No repository README existed.
- No declared license existed.
- No contribution, security, or issue management guidance existed.
- Generated or machine-local artifacts were not ignored.
- No CI existed to validate firmware compilation.

### Low

- Naming mixes French and English.
- Proteus and portable firmware responsibilities were not separated.
- No release or changelog process existed.

## Remediation Applied

- Added professional repository documentation.
- Added `.gitignore` and `.editorconfig`.
- Added a portable Arduino firmware path.
- Added GitHub Actions compile workflow.
- Added issue and pull request templates.
- Added changelog and security policy.
- Added license recommendation without changing legal licensing.

## Remaining Work

- Maintainers should select and add a license.
- Decide whether committed Proteus backup/log files should be removed in a separate cleanup PR.
- Add hardware calibration procedure.
- Add test vectors or hardware-in-the-loop validation.
- Add a release tag once firmware behavior is accepted.
