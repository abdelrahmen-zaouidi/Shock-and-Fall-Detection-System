# Security Policy

## Supported Versions

This repository does not currently publish versioned releases. Security fixes should target the `main` branch until a release process is introduced.

## Reporting a Vulnerability

Do not open a public issue for sensitive vulnerabilities, leaked credentials, private keys, or exploitable hardware control behavior.

Preferred reporting path:

1. Use GitHub private vulnerability reporting if it is enabled for this repository.
2. If private reporting is not enabled, contact the maintainers privately before publishing details.
3. Provide reproduction steps, affected files, expected impact, and any suggested remediation.

## Security Scope

Relevant security issues include:

- leaked credentials or private keys,
- unsafe firmware behavior that can suppress alarms,
- unvalidated remote command paths in future connected versions,
- insecure MQTT, GSM, Wi-Fi, or cloud integrations,
- unsafe default configuration for production deployments.

## Embedded Safety Notice

This project is an academic/prototype shock and fall detector. It is not a certified elevator safety controller. Any real elevator deployment requires engineering validation, fail-safe design, regulatory review, and integration with certified safety systems.
