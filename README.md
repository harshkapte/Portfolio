# Harsh Kapte — Portfolio

A single-page developer portfolio built around a cyber-industrial, hardware-telemetry aesthetic — dense grid lines, glitching headers, and terminal-style UI panels standing in for the usual card-and-hero template. No build step, no dependencies — just HTML, CSS, and vanilla JS.

**[Live Demo →](#)** *(https://harshkapte.github.io/Portfolio/)*

---

## Features

- **Glitch-text hero** with a live "system diagnostics" terminal panel and animated stat counters
- **Scrolling marquee ticker** of core skills and concepts
- **Live skill matrix** — categorized bento grid across programming, hardware, wireless/simulation, and systems domains
- **Interactive project cards** styled as diagnostic units, with expandable detail toggles
- **Research/experience log** rendered as a timestamped feed
- **Animated domain-load bars** for coursework, triggered on scroll into view
- Fully responsive layout, keyboard-focus visible, and respects `prefers-reduced-motion`

## Tech Stack

- HTML5 (semantic markup)
- CSS3 (custom properties, grid/flexbox, no framework)
- Vanilla JavaScript (no libraries or build tools)
- [Google Fonts](https://fonts.google.com/): Space Mono, JetBrains Mono, Syne

## Getting Started

This is a static, single-file site — no installation or build process required.

```bash
git clone https://github.com/<your-username>/<repo-name>.git
cd <repo-name>
```

Then just open `index.html` in your browser, or serve it locally:

```bash
python3 -m http.server 8000
```

and visit `http://localhost:8000`.

## Deployment

Since it's a single static HTML file, you can deploy it anywhere:

- **GitHub Pages** — enable Pages on this repo, pointing to the root of `main`
- **Netlify / Vercel** — drag-and-drop the folder or connect the repo
- **Any static host** — just upload `index.html`

## Customization

All content lives inline in `index.html`:

- **Skills** — edit the `.chip-list` items inside each `.matrix-cell`
- **Projects** — duplicate a `.proj-card` block and update the stack tags and `.proj-details` list
- **Experience** — add a `.feed-item` block inside `.feed`
- **Colors / fonts** — tweak the CSS custom properties at the top of the `<style>` block (`--cyan`, `--magenta`, `--amber`, `--green`, `--display`, `--mono`)

## License

Feel free to fork and adapt this for your own portfolio. Attribution appreciated but not required.

## Contact

- **Email:** harshkapte1404@gmail.com
- **LinkedIn:** [linkedin.com/in/harshkapte](https://linkedin.com/in/harshkapte)
- **Location:** Nagpur, India
