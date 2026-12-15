# Deploying 0PLAYER Web

1. Open the repository's **Actions** tab.
2. Select **Build 0PLAYER Web** and inspect the latest run.
3. A successful run must contain the artifact named **0PLAYER-Web**.
4. Download and extract that artifact. It contains the complete static web build.
5. Publish the extracted directory to a static host (GitHub Pages, Netlify, Cloudflare Pages, etc.).

The repository's source `web/index.html` is not independently playable. The generated JS, WASM, and preload data files are required.

A green workflow is a necessary build check, not a substitute for testing the game in an actual WebGL2 browser on desktop and mobile.
