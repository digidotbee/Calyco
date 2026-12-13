# CALYCO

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

## Deploy when ready

This repository contains no deployment automation. Before launch, confirm the company name and About text, then check the page on a phone and a desktop.

For [Cloudflare Pages](https://developers.cloudflare.com/pages/framework-guides/deploy-anything/), connect this repository when ready to publish and use these settings.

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
