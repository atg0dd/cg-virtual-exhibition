# Generative AI Usage

The course asks every project to state where generative AI tools were used.
This file lists what we used, what for, and how we made sure the result is our own work.

## Tools and what they were used for

| Tool | Used by | What it was used for |
|---|---|---|
| Claude (Anthropic) | Team | Coding help: explaining OpenGL / GLSL techniques (shadow mapping, cube maps, HDR, ray picking), drafting and refactoring code, finding the cause of build and rendering bugs, reviewing pull requests. Writing help for the README, docs and the technical report, and layout help for the presentation slides. |
| Google Gemini | Bayasgalan | Concept image of the finished exhibition ([`final_goal.png`](final_goal.png)), used as the visual target for the room layout, lighting and materials. It is not used inside the program. |

## How we worked with AI

- **AI output was a starting point, not the final result.** Suggested code was read, edited and simplified until the person responsible understood it and could explain it. Code we could not explain was not merged.
- **Parts of the code were written by hand.** Team members wrote and adjusted code themselves, especially in their own files, and tuned values (positions, colors, light settings) by running the program and looking at the result.
- **Everything was reviewed.** Features were merged through pull requests on GitHub (23 in total), and each change was read by the team before it went into `main`.
- **Everything was built and tested by us.** Each member built the program and tested their own features before merging, for example:
  - Baterdene: walking into every pedestal and sliding along it, left-clicking each exhibit (also one behind another) to check that the nearest one is picked.
  - Enkhjin: checking every exhibit's info card, the help window and the wall decoration in the running program.
  - Bayasgalan: comparing every rendering feature on and off in the control panel (shadows, reflections, bloom, tone mapping, gamma, triplanar mapping), and checking for rendering artifacts.
- **Facts were checked.** Years, creators and history texts for the exhibits and the timeline were checked against the original sources listed in [`ASSETS.md`](ASSETS.md).
- **No AI-generated assets.** All models and textures come from the sources in [`ASSETS.md`](ASSETS.md); the timeline, title sign and nameplates are drawn by our own script (`tools/make_panels.py`).
