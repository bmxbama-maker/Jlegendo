# APK build from an Android phone (no computer required)

This project includes a GitHub Actions workflow at `.github/workflows/android-apk.yml`.
It builds a debug APK in GitHub's cloud; it does not build PUBG/game integration.

1. In your phone browser, sign in to GitHub and create a **private** repository.
2. Extract this ZIP on your phone. Open the repository on GitHub in the browser and use **Add file → Upload files**. Upload the contents of the `jlegendo-android` folder (including the hidden `.github` folder; if the mobile page cannot select hidden files, use GitHub's desktop-site view or GitHub mobile browser view).
3. Commit the upload to the `main` branch.
4. Open the repository's **Actions** tab, choose **Build Android APK**, then tap **Run workflow** if it has not started automatically.
5. When the run finishes successfully, open it and download the **jlegendo-debug-apk** artifact. Extract the artifact ZIP; it contains `app-debug.apk`.
6. Open `app-debug.apk` on the Xiaomi 13T Pro and follow Android's installation prompts. Only install APKs you trust.

The APK is unsigned for Play Store distribution (Android debug-signed for local testing). The app's current floating menu is a static preview; it is not connected to PUBG and its menu controls do not operate game features.
