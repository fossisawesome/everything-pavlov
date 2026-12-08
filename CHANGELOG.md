# Changelog

Plugin version history. Docs and skills changes are listed here too. Bump `version` in `.claude-plugin/plugin.json` for each release; without a bump, installed users get no update.

## Unreleased

## 1.2.0 (2026-12-08)
- Added [Linux setup](getting-started/linux-setup.md): running the Modkit's Windows UE 5.1.1 under Wine on a Wayland desktop, with problems, fixes and abandoned approaches.
- Added `tools/linux/`: setup, launcher and helper scripts and their C sources (nested Xwayland display, focus keeper, region and clipboard bridges, file drop, NuGet prefetch for AutomationTool).
- Added the [L] tag (done on a Linux machine), a Linux section in open questions, and Linux routes in `AGENTS.md`, the `modkit-setup` and `troubleshooting` skills and the `troubleshooter` agent.

## 1.1.0 (2026-12-08)
- Added a self-improvement loop: every skill has an "Improve this skill" section, the read-only agents report `Gaps:`, and `kb-maintainer` also checks skills and agents that route to a changed doc.
- Added this changelog and the README section "Self-improvement".

## 1.0.0 (2026-12-08)
- First release: nine skills, four sub-agents, the knowledge base, and the plugin and marketplace manifests.
