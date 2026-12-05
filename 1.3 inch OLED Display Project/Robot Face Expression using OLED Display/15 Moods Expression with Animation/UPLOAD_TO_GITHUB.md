# Uploading the repository to GitHub

## Repository name

Use this repository slug (GitHub repository names cannot contain spaces):

`Robot-Face-Expression-using-OLED-Display`

The human-readable project title remains **Robot Face Expression using OLED Display**.


## Suggested repository metadata

- **Description:** An ESP32-based desktop mood display with 15 animated robot expressions using a 1.3-inch SH1106 OLED.
- **Topics:** `esp32`, `arduino`, `oled`, `u8g2`, `embedded-systems`, `robot-face`, `animation`, `open-source`
- **Default branch:** `main`

## Option A — GitHub website

1. Create a new GitHub repository with the name above.
2. Choose Public or Private.
3. Do not initialize another README / license if uploading this prepared folder as-is.
4. Extract the ZIP archive on your computer.
5. Open the extracted project folder.
6. Upload the folder contents while preserving all subfolders, including hidden `.github` files. If the browser upload does not include hidden files, use Git command line or GitHub Desktop.
7. Commit with a message such as `docs: prepare MOOD-BOT repository release`.

## Option B — Git command line

Open a terminal in the extracted repository root (the folder containing `README.md`):

```bash
git init
git add .
git commit -m "docs: prepare MOOD-BOT repository release"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/Robot-Face-Expression-using-OLED-Display.git
git push -u origin main
```

Replace `YOUR-USERNAME` with your GitHub username. Do not type the placeholder literally.

## Before making the repository public

- Fill the exact software versions in `documentation/development_environment.md`.
- Review the test status in `documentation/testing_results.md`.
- Add only real hardware photos and real OLED screenshots in `media/`.
- Do not upload Wi-Fi passwords, credentials, personal information or unrelated files.
- Run the GitHub Actions compile workflow and check its result on the Actions tab.

## Add photos, screenshots and demo media

See `documentation/media_upload_guide.md` for exact paths, filenames and README instructions.
