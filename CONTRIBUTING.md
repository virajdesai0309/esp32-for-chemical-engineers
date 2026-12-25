# Contributing

You don't need to be an expert. "I got stuck at step 4" is a useful contribution.

## Ways to help

- **Ask or report:** open an issue if something is wrong, unclear or didn't work for you. Say which lesson, which board, and what you saw.
- **Improve an analogy:** if a process comparison is misleading, suggest a better one.
- **Share your build:** add a photo and a short note on what differed.
- **Add a lesson:** open an issue first so we can agree where it fits.

## Adding a lesson

1. Copy [`reference/lesson-template.md`](reference/lesson-template.md) into a new numbered folder and rename it `README.md`.
2. Put pictures in that lesson's `images/` folder, following the [image guide](reference/image-guide.md).
3. Put code in a `code/` folder. An Arduino sketch must sit in a folder with the same name as the `.ino` file.
4. Simulate the circuit, or build it, before you submit. Say which you did.

## Ground rules

- Low voltage only. No mains.
- Include a wiring diagram, not just a wiring table.
- Never commit Wi-Fi passwords. Keep them in `secrets.h`, which Git ignores.
- Use your own images, or images you have permission to share.
- No confidential plant data, tag lists or drawings from your employer.
