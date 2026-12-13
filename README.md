# CALYCO

[View the live site](https://digidotbee.github.io/Calyco/)

The CALYCO company website is a single static page with a burgundy glass wordmark, an About panel, and a clock set to Las Vegas time. The reflection plays once and respects reduced-motion preferences.

## Preview the site

Open [dist/index.html](dist/index.html) from a local copy of this repository. To preview it over HTTP, run this command from the repository root with Python 3 installed.

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory dist
```

Visit [localhost:8000](http://127.0.0.1:8000) and press Ctrl+C in the terminal to stop the server.

## Edit the site

| File | Purpose |
| --- | --- |
| [dist/index.html](dist/index.html) | Page copy, title, metadata, and About panel |
| [dist/style.css](dist/style.css) | Typography, layout, glass reflection, and reduced motion |
| [dist/company.js](dist/company.js) | About controls and local time |
| [art/glass.cpp](art/glass.cpp) | Original 3D lettering, lighting, and shadows |
| [dist/type](dist/type) | Local fonts and their licenses |

All assets are included. The page requires no build step, database, API keys, or external font service. Only the files in `dist/` are needed for hosting.

## Publish updates on GitHub Pages

GitHub Pages serves the root of the [gh-pages branch](https://github.com/digidotbee/Calyco/tree/gh-pages). Changes to `main` stay out of the live site until you publish them.

1. Preview the updated `dist/` folder on `main`.
2. Copy the contents of `dist/` to the root of `gh-pages` so `index.html` sits at the top level. Keep the empty `.nojekyll` file.
3. Commit and push to `gh-pages`. Check the [Pages deployment](https://github.com/digidotbee/Calyco/actions), then test the lettering, About panel, and clock on the live site.

## Optional Cloudflare Pages setup

If you move the site to [Cloudflare Pages](https://developers.cloudflare.com/pages/framework-guides/deploy-anything/), connect this repository and use these settings.

| Setting | Value |
| --- | --- |
| Production branch | `main` |
| Framework preset | None |
| Root directory | Repository root |
| Build command | `exit 0` |
| Build output directory | `dist` |

Check the generated site before connecting a custom domain. Keep the DNS records for email separate from the website configuration.

## Optional artwork rendering

The finished images are checked in. To regenerate them after editing the lettering, run `bash art/render.sh` on Linux with a C++17 compiler (`g++` with OpenMP), FFmpeg, and ImageMagick 7. The script replaces `dist/calyco.webp` and `dist/refraction.webp`. Review the two images together before committing changes.
