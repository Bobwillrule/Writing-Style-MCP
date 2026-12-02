# Writing Style MCP

Writing Style MCP is a planned local-first C++ tool for drafting in your own voice in ChatGPT Desktop. It uses writing samples you choose to suggest style rules. When you ask for a draft, ChatGPT can request the rules you approved for that kind of writing and, if you allow it, a short example from your work.

**Project status:** The Phase 1 build produces two Windows executables, `style_cli` and `style_mcp`. Both support `--version`. The next phase adds the first MCP tool. Desktop Work compatibility will be tested once that tool is packaged.

## Build on Windows x64

Install Visual Studio 2022 or its Build Tools with the **Desktop development with C++** workload and a Windows SDK. Have Git and CMake 3.21 or newer on your PATH. The Developer PowerShell provided by Visual Studio includes CMake when the C++ CMake tools component is installed.

Set `VCPKG_ROOT` to a bootstrapped vcpkg checkout. For a new installation, run the following once in PowerShell.

```powershell
$env:VCPKG_ROOT = Join-Path $env:USERPROFILE "vcpkg"
git clone https://github.com/microsoft/vcpkg.git "$env:VCPKG_ROOT"
& "$env:VCPKG_ROOT\bootstrap-vcpkg.bat" -disableMetrics
```

From the project root, run these commands in a shell with `VCPKG_ROOT` set. The configure preset restores the pinned JSON dependency. A first restore needs network access or a populated vcpkg cache.

```powershell
cmake --preset windows-x64
cmake --build --preset windows-x64
ctest --preset windows-x64
.\build\windows-x64\Debug\style_cli.exe --version
.\build\windows-x64\Debug\style_mcp.exe --version
```

The last two commands print `style_cli 0.1.0` and `style_mcp 0.1.0`.

## How drafting will work

1. **Import your writing.** Use the local command-line tool to preview and import `.txt` or `.md` samples. Label each one as an email, application, or piece of technical writing.
2. **Review the patterns.** For example, the tool might notice that four of your five emails open with a one-sentence request. You decide whether to turn that observation into a rule, edit it, or skip it.
3. **Ask for a draft in ChatGPT.** Select the plugin in Desktop Work and ask, “Write a follow-up email to a recruiter in my style.” ChatGPT calls `get_style_context` through the Model Context Protocol (MCP). The local server looks up your email rules and eligible examples. ChatGPT uses that context to write the reply.

## Learning from edits

A later milestone will let you say, “Rewrite this without em dashes and save that feedback.” With feedback capture enabled, ChatGPT can send the original draft, the rewrite, and your correction to a local review queue. Your correction tells the tool which change mattered. If the rewrite also shortened a paragraph, that edit alone is insufficient evidence that you prefer shorter paragraphs. You review suggested rules before they affect future drafts.

## Local storage and sharing

The proposed C++20 application uses SQLite with FTS5 to store and search samples on your computer. ChatGPT receives approved style guidance when it calls the tool. Sharing excerpts is off by default and requires both a global opt-in and permission for the individual sample. The initial local database design stores text in plaintext under your Windows user account.

## Project documents

- For the architecture, MCP interface, data lifecycle, and privacy controls, see the [technical design](TECHNICAL_DESIGN.md).
- For the build order, suggested commits, and acceptance checks, see the [implementation plan](IMPLEMENTATION_PLAN.md).
