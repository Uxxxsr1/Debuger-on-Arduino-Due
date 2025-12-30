#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// Пины кнопок (с подтяжкой к VCC, нажатие = LOW)
#define BTN_UP       2
#define BTN_DOWN     3
#define BTN_SELECT   4

// I2C LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Меню
int menuIndex = 0;
const int menuItems = 3;
const char* menuTitles[] = {
  "1. Read data",
  "2. Send data",
  "3. Get info"
};

// Глобальный указатель на SoftwareSerial (для чтения)
SoftwareSerial* readSerial = nullptr;

// Вспомогательная функция: проверить, занят ли пин кнопками
bool isPinReserved(int pin) {
  return (pin == BTN_UP || pin == BTN_DOWN || pin == BTN_SELECT);
}

// Функция: чтение данных по SoftwareSerial
void readData() {
  static int step = 0;
  static int rxPin = 8;  // безопасный начальный RX (не 2,3,4!)
  static int txPin = 9;  // безопасный начальный TX

  while (true) { // будем управлять выходом вручную
    lcd.clear();

    if (step == 0) {
      lcd.setCursor(0, 0);
      lcd.print("RX Pin:");
      lcd.setCursor(9, 0);
      lcd.print(rxPin);

      delay(100);
      if (digitalRead(BTN_UP) == LOW) {
        rxPin++;
        if (rxPin > 13) rxPin = 13;
        if (isPinReserved(rxPin)) rxPin += 2; // пропустить 2,3,4
        if (rxPin > 13) rxPin = 5; // вернуться в диапазон
        delay(200);
      } else if (digitalRead(BTN_DOWN) == LOW) {
        rxPin--;
        if (rxPin < 5) rxPin = 13;
        if (isPinReserved(rxPin)) rxPin -= 2;
        if (rxPin < 5) rxPin = 13;
        delay(200);
      } else if (digitalRead(BTN_SELECT) == LOW) {
        step = 1;
        delay(300);
      }
      continue; // остаёмся в цикле, не выходим
    }

    if (step == 1) {
      lcd.setCursor(0, 0);
      lcd.print("TX Pin:");
      lcd.setCursor(9, 0);
      lcd.print(txPin);

      delay(100);
      if (digitalRead(BTN_UP) == LOW) {
        txPin++;
        if (txPin > 13) txPin = 13;
        if (isPinReserved(txPin)) txPin += 2;
        if (txPin > 13) txPin = 5;
        delay(200);
      } else if (digitalRead(BTN_DOWN) == LOW) {
        txPin--;
        if (txPin < 5) txPin = 13;
        if (isPinReserved(txPin)) txPin -= 2;
        if (txPin < 5) txPin = 13;
        delay(200);
      } else if (digitalRead(BTN_SELECT) == LOW) {
        step = 2;
        delay(300);
      }
      continue;
    }

    if (step == 2) {
      // Проверка на конфликт (на всякий случай)
      if (isPinReserved(rxPin) || isPinReserved(txPin)) {
        lcd.print("ERR: Bad pins!");
        lcd.setCursor(0, 1);
        lcd.print("Avoid 2,3,4");
        delay(2000);
        step = 0;
        continue;
      }

      lcd.print("Init UART...");
      delay(300);

      // Создаём SoftwareSerial
      readSerial = new SoftwareSerial(rxPin, txPin);
      readSerial->begin(9600);
      delay(100);

      lcd.clear();
      lcd.print("Reading...");

      // Ждём данные до 2 секунд
      unsigned long start = millis();
      while (millis() - start < 2000) {
        if (readSerial->available()) break;
        delay(10);
      }

      lcd.clear();
      if (readSerial->available()) {
        String data = readSerial->readString();
        Serial.println("Received: " + data);
        lcd.print("Data:");
        lcd.setCursor(0, 1);
        if (data.length() > 16) data = data.substring(0, 16);
        lcd.print(data);
      } else {
        lcd.print("No data");
        lcd.setCursor(0, 1);
        lcd.print("Timeout");
      }

      delay(2000);

      // Освобождение ресурсов
      delete readSerial;
      readSerial = nullptr;

      // Возврат в меню
      step = 0;
      break; // выходим из while(true)
    }
  }
}

// Заглушка — отправка данных (реализуйте по аналогии)
// Отправка данных через SoftwareSerial
void sendData() {
  static int step = 0;
  static int rxPin = 8;  // для приёма эха (опционально)
  static int txPin = 9;  // основной TX

  while (true) {
    lcd.clear();

    if (step == 0) {
      lcd.setCursor(0, 0);
      lcd.print("RX Pin:");
      lcd.setCursor(9, 0);
      lcd.print(rxPin);

      delay(100);
      if (digitalRead(BTN_UP) == LOW) {
        rxPin++;
        if (rxPin > 13) rxPin = 13;
        if (isPinReserved(rxPin)) rxPin += 2;
        if (rxPin > 13) rxPin = 5;
        delay(200);
      } else if (digitalRead(BTN_DOWN) == LOW) {
        rxPin--;
        if (rxPin < 5) rxPin = 13;
        if (isPinReserved(rxPin)) rxPin -= 2;
        if (rxPin < 5) rxPin = 13;
        delay(200);
      } else if (digitalRead(BTN_SELECT) == LOW) {
        step = 1;
        delay(300);
      }
      continue;
    }

    if (step == 1) {
      lcd.setCursor(0, 0);
      lcd.print("TX Pin:");
      lcd.setCursor(9, 0);
      lcd.print(txPin);

      delay(100);
      if (digitalRead(BTN_UP) == LOW) {
        txPin++;
        if (txPin > 13) txPin = 13;
        if (isPinReserved(txPin)) txPin += 2;
        if (txPin > 13) txPin = 5;
        delay(200);
      } else if (digitalRead(BTN_DOWN) == LOW) {
        txPin--;
        if (txPin < 5) txPin = 13;
        if (isPinReserved(txPin)) txPin -= 2;
        if (txPin < 5) txPin = 13;
        delay(200);
      } else if (digitalRead(BTN_SELECT) == LOW) {
        step = 2;
        delay(300);
      }
      continue;
    }

    if (step == 2) {
      if (isPinReserved(rxPin) || isPinReserved(txPin)) {
        lcd.print("ERR: Bad pins!");
        lcd.setCursor(0, 1);
        lcd.print("Avoid 2,3,4");
        delay(2000);
        step = 0;
        continue;
      }

      lcd.print("Init UART TX...");
      delay(300);

      SoftwareSerial sendSerial(rxPin, txPin);
      sendSerial.begin(9600);
      delay(100);

      // Отправляем тестовое сообщение
      String message = "Hello from Arduino!";
      sendSerial.print(message);
      Serial.println("Sent: " + message);

      lcd.clear();
      lcd.print("Sent:");
      lcd.setCursor(0, 1);
      lcd.print(message.substring(0, 16));

      delay(2000);

      step = 0;
      break;
    }
  }
}

// Получение информации о плате
void getInfo() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Board Info");

  delay(1500);

  // Выводим информацию постранично (2 строки за раз)
  const char* infoLines[] = {
    "Model: Arduino",
    "Uno/Nano/Mini",
    "CPU: 16 MHz",
    "Flash: ~30kB",
    "RAM: 2kB",
    "EEPROM: 1kB",
    "Firmware: v1.0",
    "I2C LCD: 0x27"
  };
  const int totalLines = sizeof(infoLines) / sizeof(infoLines[0]);

  for (int i = 0; i < totalLines; i += 2) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(infoLines[i]);
    if (i + 1 < totalLines) {
      lcd.setCursor(0, 1);
      lcd.print(infoLines[i + 1]);
    }
    delay(2500); // показ каждой пары строк — 2.5 сек
  }

  // Вернёмся в меню
}

// Отображение меню
void displayMenu() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(">");
  lcd.print(menuTitles[menuIndex]);
  lcd.setCursor(0, 1);
  int next = (menuIndex + 1) % menuItems;
  lcd.print(" ");
  lcd.print(menuTitles[next]);
}

// Обработка выбора пункта меню
void selectMenuItem() {
  switch (menuIndex) {
    case 0: readData(); break;
    case 1: sendData(); break;
    case 2: getInfo(); break;
  }
  // После завершения — меню отобразится в loop()
}

// Настройка
void setup() {
  Serial.begin(115200);

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  displayMenu();
}

// Основной цикл
void loop() {
  if (digitalRead(BTN_UP) == LOW) {
    menuIndex = (menuIndex + menuItems - 1) % menuItems;
    displayMenu();
    delay(200);
  }

  if (digitalRead(BTN_DOWN) == LOW) {
    menuIndex = (menuIndex + 1) % menuItems;
    displayMenu();
    delay(200);
  }

  if (digitalRead(BTN_SELECT) == LOW) {
    selectMenuItem();
    displayMenu(); // вернуться в меню после выполнения
    delay(300);
  }

  delay(50); // небольшая задержка для стабильности
}