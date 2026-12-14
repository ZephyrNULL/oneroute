# Security Policy

## Supported Versions

| Version | Supported | Notes |
|---------|-----------|-------|
| 0.1.0   | ✅        | Current release |
| < 0.1.0 | ❌        | Unsupported |

## Reporting a Vulnerability

Please do **not** file public issues for security vulnerabilities. Report them privately:

- **GitHub Security Advisories**: Use the "Report a vulnerability" button on this repository.
- **Email**: security@omniagent.local (placeholder — configure before release)

### Response Timeline

| Step | Timeline |
|------|----------|
| Initial acknowledgment | Within 72 hours |
| Triage / severity assignment | Within 7 days |
| Status updates | Every 7 days until resolved |
| Public disclosure | After fix is released, with credit |

## Threat Model

1. **Keys at rest** — API keys are never stored in plaintext. On Windows, keys are encrypted via DPAPI/Credential Manager; on Linux via libsecret; with an AES-256-GCM encrypted-file fallback protected by a passphrase (Argon2id KDF).
2. **Network** — TLS verification is always on. Optional certificate pinning. No insecure flags in release builds. Local gateway bound to 127.0.0.1 by default.
3. **Tool execution** — File tools are sandboxed to a user-selected workspace (canonicalized paths, traversal and symlink escapes blocked). Shell requires explicit user confirmation, timeouts, output caps, and an optional allow/deny list.
4. **Prompt injection** — Tool/web output is treated as untrusted data and clearly labeled in agent context.
5. **Cross-provider data exposure via failover** — A conversation or workspace marked **sensitive** never fails over to untrusted/free third-party providers. Users see a one-time warning that failover sends the prompt to a different company, and may restrict failover to an explicit allow-list or "local models only". Secrets are never leaked between providers and are redacted in all logs.

## Secure-Storage Design

- Primary OS keystore (DPAPI / libsecret) preferred.
- Encrypted-file fallback: AES-256-GCM, key derived from user passphrase via Argon2id.
- All secret handles are opaque `SecretRef` values; the plaintext is never written to log or UI.

## Hardening Measures

- Compiler hardening: `-fstack-protector-strong`, `-D_FORTIFY_SOURCE=2`, `-fPIE -pie`, `/GS`, `/guard:cf`, ASLR/DEP, high-entropy ASLR.
- JSON from providers and the local server is strictly validated (fuzz-friendly parsers).
- Dependency pinning via vcpkg manifest `builtin-baseline`.
- Dependabot, CodeQL, and gitleaks in CI.
- No telemetry by default.

## Safe-Usage Guide

- Review provider `data_sensitivity` before enabling failover for sensitive conversations.
- Use local-only providers (Ollama/LM Studio) for highly sensitive workloads.
- Restrict shell tool to an allow-list of commands.
- Bind the local gateway to 127.0.0.1; opt into LAN binding only with explicit warning.

## Disclosure Policy

We follow coordinated disclosure. Fixes are developed in a private branch, released, and then disclosed with credit to the reporter (unless they request anonymity).

## Dependency / Supply-Chain Practices

- All third-party dependencies pinned via vcpkg manifest with `builtin-baseline`.
- Dependabot monitors for updates; gitleaks scans for secrets; CodeQL analyzes for vulnerabilities.
- Vendored code (if any) is clearly attributed and licensed compatibly.
