# Edge Detection Assignment

Complete implementation of Android app with real-time edge detection and TypeScript web page.

## 📱 Android App

**What it does:**
- Opens camera feed using Camera2 API
- Sends each frame to C++ via JNI
- Applies Canny edge detection using OpenCV
- Renders processed frames using OpenGL ES

**Pipeline:** Camera → JNI → OpenCV (C++) → OpenGL ES → Screen

### Build & Run Android App

#### Prerequisites
- Android Studio (latest version)
- Android device or emulator (API 21+)
- OpenCV Android SDK (will be downloaded automatically via Gradle)

#### Steps
1. Open Android Studio
2. Click "Open an Existing Project"
3. Navigate to `android-app` folder
4. Wait for Gradle sync to complete
5. Connect Android device (enable USB debugging) or start emulator
6. Click "Run" (green play button) or press Shift+F10
7. Grant camera permissions when prompted

#### Manual Build (Command Line)
```powershell
cd android-app
.\gradlew assembleDebug
.\gradlew installDebug
```

### Expected Result
When you run the app, you'll see:
- Black screen with white edges outlining objects in real-time
- Live camera feed processed through Canny edge detection
- Smooth OpenGL rendering at ~30 FPS

---

## 🌐 TypeScript Web Page

**What it does:**
- Displays a static processed frame from the Android app
- Shows metadata: resolution, FPS, algorithm, timestamp

### Build & Run Web Page

#### Prerequisites
- Node.js and npm installed

#### Steps
```powershell
cd web-page
npm install
npm run build
npm run serve
```

Then open: http://localhost:8000

#### Note About Image
The web page expects a file named `sample_edge_detection.jpg` in the `web-page` folder.

**To export a frame from Android:**
1. Take a screenshot while the app is running
2. Save it as `sample_edge_detection.jpg`
3. Place it in the `web-page` folder
4. Refresh the browser

---

## 📂 Project Structure

```
assignment/
├── android-app/
│   ├── app/
│   │   ├── src/main/
│   │   │   ├── java/com/example/edgedetection/
│   │   │   │   ├── MainActivity.kt
│   │   │   │   ├── CameraPreviewRenderer.kt
│   │   │   │   └── NativeLib.kt
│   │   │   ├── cpp/
│   │   │   │   ├── native-lib.cpp
│   │   │   │   └── CMakeLists.txt
│   │   │   ├── res/
│   │   │   │   ├── layout/activity_main.xml
│   │   │   │   └── values/strings.xml
│   │   │   └── AndroidManifest.xml
│   │   └── build.gradle
│   ├── build.gradle
│   └── settings.gradle
├── web-page/
│   ├── index.html
│   ├── index.ts
│   ├── package.json
│   └── tsconfig.json
└── README.md
```

---

## 🔧 Technical Details

### Android App Stack
- **Language:** Kotlin
- **Camera:** Camera2 API
- **Image Processing:** OpenCV (C++ via JNI)
- **Rendering:** OpenGL ES 2.0
- **Build System:** Gradle with CMake for native code

### Web Page Stack
- **Language:** TypeScript
- **Build Tool:** tsc (TypeScript compiler)
- **Server:** Python HTTP server (for local testing)

---

## 🚀 Quick Start Summary

**Android:**
```powershell
cd android-app
# Open in Android Studio and click Run
```

**Web:**
```powershell
cd web-page
npm install ; npm run build ; npm run serve
# Open http://localhost:8000
```

---

## ✅ Assignment Checklist

- ✅ Android app shows live camera feed
- ✅ Frames sent to C++ via JNI
- ✅ Canny edge detection applied in C++
- ✅ OpenGL ES renders processed frames
- ✅ TypeScript web page displays static frame
- ✅ Web page shows metadata (resolution, FPS)
- ✅ Complete project structure with build files
- ✅ README with instructions

---

## 📝 Notes

- The Android app requires camera permissions at runtime
- OpenCV is included via Gradle dependencies
- The web page is standalone and doesn't communicate with the Android app
- For best performance, test on a physical Android device
