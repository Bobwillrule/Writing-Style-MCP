# Writing Style MCP

Writing Style MCP is a planned local-first C++ tool for drafting in your own voice in ChatGPT Desktop. It uses writing samples you choose to suggest style rules. When you ask for a draft, ChatGPT can request the rules you approved for that kind of writing and, if you allow it, a short example from your work.

**Project status:** Design stage. This repository currently contains the technical design and implementation plan. The first milestone is to verify that ChatGPT Desktop Work on Windows x64 can launch the local C++ server and call it from a conversation.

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
