#include <BleKeyboard.h>

BleKeyboard bleKeyboard("AndroidController", "ESP32_Inc", 100);
bool deviceConnected = false;

void setup() {
  Serial.begin(115200);
  bleKeyboard.begin();
  Serial.println("📱 Android HID Controller Started");
  Serial.println("📄 Type 'help' to see available Android commands.");
}

void typeSlow(String text, int charDelay = 40) {
  for (int i = 0; i < text.length(); i++) {
    bleKeyboard.print(String(text[i]));
    delay(charDelay);
  }
}

// Android uses different key combinations
void sendAndroidCombo(uint8_t modifier, char keyChar) {
  bleKeyboard.press(modifier);
  bleKeyboard.press(keyChar);
  delay(100);
  bleKeyboard.releaseAll();
  delay(500);
}

void sendCtrlKey(char keyChar) {
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press(tolower(keyChar));
  delay(100);
  bleKeyboard.releaseAll();
}

void sendArrowKey(String direction) {
  direction.toUpperCase();
  if (direction == "LEFT") bleKeyboard.write(KEY_LEFT_ARROW);
  else if (direction == "RIGHT") bleKeyboard.write(KEY_RIGHT_ARROW);
  else if (direction == "UP") bleKeyboard.write(KEY_UP_ARROW);
  else if (direction == "DOWN") bleKeyboard.write(KEY_DOWN_ARROW);
}

void takeScreenshot() {
  // Android: Power + Volume Down
  // Note: This requires the Android device to accept these key combinations
  Serial.println("📸 Taking screenshot (Power + Vol Down)");
  bleKeyboard.press(KEY_LEFT_CTRL); // Simulating power button
  bleKeyboard.press(KEY_LEFT_SHIFT); // Simulating volume down
  delay(500);
  bleKeyboard.releaseAll();
}

void openAppDrawer() {
  // Simulate home button press, then swipe up gesture
  Serial.println("📱 Opening app drawer");
  bleKeyboard.write(KEY_ESC); // Home equivalent
  delay(500);
  // Note: Swipe gestures can't be simulated via HID keyboard
}

void goHome() {
  Serial.println("🏠 Going to home screen");
  bleKeyboard.write(KEY_ESC); // ESC often works as back/home
}

void goBack() {
  Serial.println("⬅️ Going back");
  bleKeyboard.write(KEY_BACKSPACE);
}

void openRecents() {
  Serial.println("📋 Opening recent apps");
  // This varies by Android version - try Alt+Tab equivalent
  bleKeyboard.press(KEY_LEFT_ALT);
  bleKeyboard.press(KEY_TAB);
  delay(100);
  bleKeyboard.releaseAll();
}

void openNotifications() {
  Serial.println("🔔 Opening notifications");
  // Simulate swipe down from top - not possible with HID
  // Alternative: use accessibility shortcuts if enabled
}

void openSettings() {
  Serial.println("⚙️ Opening Settings");
  // Try to open settings via intent-like keyboard shortcut
  bleKeyboard.press(KEY_LEFT_GUI);
  bleKeyboard.press('i'); // Info/Settings
  delay(100);
  bleKeyboard.releaseAll();
}

void toggleWiFi() {
  Serial.println("📶 Toggling WiFi");
  // Quick settings toggle (if accessible via keyboard)
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press(KEY_LEFT_ALT);
  bleKeyboard.press('w');
  delay(100);
  bleKeyboard.releaseAll();
}

void toggleBluetooth() {
  Serial.println("🔵 Toggling Bluetooth");
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press(KEY_LEFT_ALT);
  bleKeyboard.press('b');
  delay(100);
  bleKeyboard.releaseAll();
}

void volumeUp() {
  Serial.println("🔊 Volume Up");
  bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
}

void volumeDown() {
  Serial.println("🔉 Volume Down");
  bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
}

void muteToggle() {
  Serial.println("🔇 Mute Toggle");
  bleKeyboard.write(KEY_MEDIA_MUTE);
}

void playPause() {
  Serial.println("⏯️ Play/Pause Media");
  bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
}

void nextTrack() {
  Serial.println("⏭️ Next Track");
  bleKeyboard.write(KEY_MEDIA_NEXT_TRACK);
}

void prevTrack() {
  Serial.println("⏮️ Previous Track");
  bleKeyboard.write(KEY_MEDIA_PREVIOUS_TRACK);
}

void openBrowser() {
  Serial.println("🌐 Opening Browser");
  // Try to simulate browser shortcut
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press(KEY_LEFT_SHIFT);
  bleKeyboard.press('b');
  delay(100);
  bleKeyboard.releaseAll();
}

void openCamera() {
  Serial.println("📷 Opening Camera");
  // Camera quick launch (varies by device)
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press(KEY_LEFT_SHIFT);
  bleKeyboard.press('c');
  delay(100);
  bleKeyboard.releaseAll();
}

void openCalculator() {
  Serial.println("🔢 Opening Calculator");
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press(KEY_LEFT_SHIFT);
  bleKeyboard.press('=');
  delay(100);
  bleKeyboard.releaseAll();
}

void searchGoogle(String query) {
  Serial.println("🔍 Searching Google for: " + query);
  // Open browser and search
  openBrowser();
  delay(2000);
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press('l'); // Focus address bar
  delay(100);
  bleKeyboard.releaseAll();
  delay(300);
  typeSlow("https://www.google.com/search?q=" + query);
  bleKeyboard.write(KEY_RETURN);
}

void openYouTube(String search = "") {
  Serial.println("📺 Opening YouTube");
  openBrowser();
  delay(2000);
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press('l');
  delay(100);
  bleKeyboard.releaseAll();
  delay(300);
  if (search.length() > 0) {
    typeSlow("https://www.youtube.com/results?search_query=" + search);
  } else {
    typeSlow("https://www.youtube.com");
  }
  bleKeyboard.write(KEY_RETURN);
}

void openWhatsApp() {
  Serial.println("💬 Opening WhatsApp Web");
  openBrowser();
  delay(2000);
  bleKeyboard.press(KEY_LEFT_CTRL);
  bleKeyboard.press('l');
  delay(100);
  bleKeyboard.releaseAll();
  delay(300);
  typeSlow("https://web.whatsapp.com");
  bleKeyboard.write(KEY_RETURN);
}

void typeRandomText() {
  Serial.println("🔤 Typing random text...");
  String randomChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 ";
  for(int i = 0; i < 30; i++) {
    char randomChar = randomChars[random(0, randomChars.length())];
    bleKeyboard.print(randomChar);
    delay(random(50, 200));
  }
}

void lockScreen() {
  Serial.println("🔒 Attempting to lock screen");
  // This is very limited on Android without root
  // Some devices might respond to power button simulation
  bleKeyboard.write(KEY_PAUSE); // Pause/Break as power button alternative
}

void showHelp() {
  Serial.println("📱 Available Android Commands:");
  Serial.println("----------------------------------");
  Serial.println("▶ home            → Go to home screen");
  Serial.println("▶ back            → Go back");
  Serial.println("▶ recents         → Open recent apps");
  Serial.println("▶ settings        → Open settings");
  Serial.println("▶ screenshot      → Take screenshot");
  Serial.println("▶ vol-up          → Volume up");
  Serial.println("▶ vol-down        → Volume down");
  Serial.println("▶ mute            → Toggle mute");
  Serial.println("▶ play-pause      → Play/Pause media");
  Serial.println("▶ next            → Next track");
  Serial.println("▶ prev            → Previous track");
  Serial.println("▶ browser         → Open browser");
  Serial.println("▶ camera          → Open camera");
  Serial.println("▶ calc            → Open calculator");
  Serial.println("▶ whatsapp        → Open WhatsApp Web");
  Serial.println("▶ youtube <search>→ Open YouTube");
  Serial.println("▶ google <search> → Search Google");
  Serial.println("▶ wifi-toggle     → Toggle WiFi");
  Serial.println("▶ bt-toggle       → Toggle Bluetooth");
  Serial.println("▶ type-random     → Type random text");
  Serial.println("▶ lock            → Lock screen (limited)");
  Serial.println("▶ LEFT/RIGHT/UP/DOWN → Arrow keys");
  Serial.println("▶ ENTER           → Press Enter");
  Serial.println("▶ CTRL+<key>      → CTRL combinations");
  Serial.println("▶ help            → Show this help");
  Serial.println("----------------------------------");
  Serial.println("⚠️  Note: Android HID support is limited");
  Serial.println("   Some functions may not work on all devices");
  Serial.println("   Root access may be required for system functions");
}

void aboutProject() {
  Serial.println();
  Serial.println("📱 === ANDROID HID CONTROLLER ===");
  Serial.println();
  Serial.println("👨‍💻 Adapted for Android from Windows version");
  Serial.println("📚 Purpose: Educational Android HID Control");
  Serial.println();
  Serial.println("⚠️  LIMITATIONS:");
  Serial.println("• Android has strict HID limitations");
  Serial.println("• System functions require special permissions");
  Serial.println("• Gesture simulation not possible via HID");
  Serial.println("• Root access needed for advanced features");
  Serial.println();
  Serial.println("💡 Tips:");
  Serial.println("• Enable USB debugging");
  Serial.println("• Grant accessibility permissions if available");
  Serial.println("• Some functions work better with external keyboard apps");
  Serial.println();
  Serial.println("🔗 Works best with:");
  Serial.println("• Bluetooth keyboard-enabled Android devices");
  Serial.println("• Devices with external keyboard support");
  Serial.println("==================================");
}

void loop() {
  if (bleKeyboard.isConnected()) {
    if (!deviceConnected) {
      deviceConnected = true;
      Serial.println("✅ Android device connected!");
    }

    if (Serial.available()) {
      String input = Serial.readStringUntil('\n');
      input.trim();
      if (input.length() == 0) return;

      // Basic navigation
      if (input.equalsIgnoreCase("home")) goHome();
      else if (input.equalsIgnoreCase("back")) goBack();
      else if (input.equalsIgnoreCase("recents")) openRecents();
      else if (input.equalsIgnoreCase("settings")) openSettings();
      else if (input.equalsIgnoreCase("screenshot")) takeScreenshot();
      
      // Volume controls
      else if (input.equalsIgnoreCase("vol-up")) volumeUp();
      else if (input.equalsIgnoreCase("vol-down")) volumeDown();
      else if (input.equalsIgnoreCase("mute")) muteToggle();
      
      // Media controls
      else if (input.equalsIgnoreCase("play-pause")) playPause();
      else if (input.equalsIgnoreCase("next")) nextTrack();
      else if (input.equalsIgnoreCase("prev")) prevTrack();
      
      // App shortcuts
      else if (input.equalsIgnoreCase("browser")) openBrowser();
      else if (input.equalsIgnoreCase("camera")) openCamera();
      else if (input.equalsIgnoreCase("calc")) openCalculator();
      else if (input.equalsIgnoreCase("whatsapp")) openWhatsApp();
      
      // Connectivity
      else if (input.equalsIgnoreCase("wifi-toggle")) toggleWiFi();
      else if (input.equalsIgnoreCase("bt-toggle")) toggleBluetooth();
      
      // Search functions
      else if (input.startsWith("youtube")) {
        if (input.length() == 7) {
          openYouTube();
        } else {
          String search = input.substring(8);
          openYouTube(search);
        }
      }
      else if (input.startsWith("google")) {
        if (input.length() == 6) {
          openBrowser();
          delay(2000);
          typeSlow("https://www.google.com");
          bleKeyboard.write(KEY_RETURN);
        } else {
          String search = input.substring(7);
          searchGoogle(search);
        }
      }
      
      // Utility functions
      else if (input.equalsIgnoreCase("type-random")) typeRandomText();
      else if (input.equalsIgnoreCase("lock")) lockScreen();
      else if (input.equalsIgnoreCase("help")) showHelp();
      else if (input.equalsIgnoreCase("about")) aboutProject();
      
      // Basic keyboard functions
      else if (input.equalsIgnoreCase("ENTER")) bleKeyboard.write(KEY_RETURN);
      else if (input.startsWith("CTRL+")) {
        String ctrlPart = input.substring(5);
        if (ctrlPart.length() == 1) {
          sendCtrlKey(ctrlPart.charAt(0));
        }
      }
      else if (
        input.equalsIgnoreCase("LEFT") || input.equalsIgnoreCase("RIGHT") ||
        input.equalsIgnoreCase("UP") || input.equalsIgnoreCase("DOWN")) {
        sendArrowKey(input);
      }
      // Type any other text directly
      else {
        Serial.print("⌨️ Typing: ");
        Serial.println(input);
        typeSlow(input);
      }
    }
  } else {
    if (deviceConnected) {
      deviceConnected = false;
      Serial.println("❌ Android device disconnected!");
    }
  }
}