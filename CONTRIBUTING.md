# Contributing to OmniAgent

Thank you for considering a contribution! OmniAgent is a C++20 desktop AI agent and gateway/router.

## How to Contribute

1. Fork the repository and create a feature branch: `git checkout -b feature/your-feature`.
2. Make your changes. Follow the [Conventional Commits](https://www.conventionalcommits.org/) convention (`feat:`, `fix:`, `docs:`, `test:`, `ci:`, `chore:`, `security:`).
3. Build and run the test suite: `cmake --build build --target omniagent_tests` and `ctest`.
4. Commit and push your branch, then open a pull request against `main`.

## Adding a Provider

Providers are data-driven JSON files in `providers/`. See `docs/adding-providers.md`.

- Each entry must define: `id`, `display_name`, `base_url`, `auth`, `api_format`, models, `pricing_tier`, `capabilities`, `allow_failover_target`, `data_sensitivity`, and `verified`.
- Mark unverified API details as `"verified": false` rather than guessing.
- Run `scripts/validate_registry.py` before submitting.

## Code Style

- C++20. Prefer `std::` abstractions, RAII, `std::string_view`, `std::optional`, `std::variant`.
- Header guard / `#pragma once` in headers.
- Namespaces: `omniagent::core`, `omniagent::providers`, `omniagent::router`, `omniagent::agent`, `omniagent::server`, `omniagent::ui`.
- No secrets, API keys, or build artifacts in commits.

## License

By contributing, you agree your contributions are licensed under the MIT License.
