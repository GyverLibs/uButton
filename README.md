[![latest](https://img.shields.io/github/v/release/GyverLibs/uButton.svg?color=brightgreen)](https://github.com/GyverLibs/uButton/releases/latest/download/uButton.zip)
[![PIO](https://badges.registry.platformio.org/packages/gyverlibs/library/uButton.svg)](https://registry.platformio.org/libraries/gyverlibs/uButton)
[![Foo](https://img.shields.io/badge/Website-AlexGyver.ru-blue.svg?style=flat-square)](https://alexgyver.ru/)
[![Foo](https://img.shields.io/badge/%E2%82%BD%24%E2%82%AC%20%D0%9F%D0%BE%D0%B4%D0%B4%D0%B5%D1%80%D0%B6%D0%B0%D1%82%D1%8C-%D0%B0%D0%B2%D1%82%D0%BE%D1%80%D0%B0-orange.svg?style=flat-square)](https://alexgyver.ru/support_alex/)
[![Foo](https://img.shields.io/badge/README-ENGLISH-blueviolet.svg?style=flat-square)](https://github-com.translate.goog/GyverLibs/uButton?_x_tr_sl=ru&_x_tr_tl=en)  

[![Foo](https://img.shields.io/badge/ПОДПИСАТЬСЯ-НА%20ОБНОВЛЕНИЯ-brightgreen.svg?style=social&logo=telegram&color=blue)](https://t.me/GyverLibs)

# uButton
Ещё одна библиотека кнопки для Arduino. Используется для "ещё одной" библиотеки энкодера [uEncoder](https://github.com/GyverLibs/uEncoder).

По API это на 99% аналог [EncButton](https://github.com/GyverLibs/EncButton), но чуточку легче (6 байт RAM на кнопку и ~650 байт флешки по предыдущим замерам) и написан в более читаемом конечно-автоматном стиле, а не на флагах.

Вес в байтах по сравнению с другими библиотеками (опрос пяти событий кнопки, результаты предыдущих замеров без рантайм-настроек):

|              | [uButton](https://github.com/GyverLibs/uButton) | [EncButton](https://github.com/GyverLibs/EncButton) | [EncButton opti](https://github.com/GyverLibs/EncButton) | [GyverButton](https://github.com/GyverLibs/GyverButton) | [OneButton](https://github.com/mathertel/OneButton) | [OneButtonTiny](https://github.com/mathertel/OneButton) | [JC_Button](https://github.com/JChristensen/JC_Button) | [AceButton](https://github.com/bxparks/AceButton) |
|--------------|-------------------------------------------------|-----------------------------------------------------|----------------------------------------------------------|---------------------------------------------------------|-----------------------------------------------------|---------------------------------------------------------|--------------------------------------------------------|---------------------------------------------------|
| Flash        | 776                                             | 1006                                                | 610                                                      | 1054                                                    | 1838                                                | 1152                                                    | 650                                                    | 1482                                              |
| SRAM         | 6                                               | 15                                                  | 6                                                        | 23                                                      | 83                                                  | 36                                                      | 24                                                     | 45                                                |
| Фич          | Очень много (20+)                               | Очень много (20+)                                   | Очень много (20+)                                        | Много (13)                                              | Средне (8)                                          | Мало (4)                                                | Крайне мало (6)                                        | Средне (7)                                        |

### Совместимость
Совместима со всеми Arduino платформами (используются Arduino-функции)

### Зависимости
- GyverIO

## Содержание
- [Использование](#usage)
- [Версии](#versions)
- [Установка](#install)
- [Баги и обратная связь](#feedback)

<a id="usage"></a>

## Использование
### Дефайны настроек
Объявлять до подключения библиотеки. Все интервалы задаются в миллисекундах. По умолчанию настройки являются константами времени компиляции и не занимают дополнительную RAM.

```cpp
#define UB_DEB_TIME 50      // дебаунс (до 255)
#define UB_HOLD_TIME 600    // время до перехода в состояние "удержание"
#define UB_STEP_TIME 400    // время до перехода в состояние "импульсное удержание"
#define UB_STEP_PRD 200     // период импульсов
#define UB_CLICK_TIME 500   // ожидание кликов
#define UB_TOUT_TIME 3000   // таймаут после взаимодействия (0 - отключён)
```

### Рантайм-настройки
Для изменения настроек отдельных экземпляров кнопки во время работы нужно объявить `UB_RUNTIME_SETTINGS` до подключения библиотеки. Значения дефайнов становятся начальными настройками каждого экземпляра. Режим добавляет 6 байт полей настроек на экземпляр, фактическое изменение `sizeof` зависит от выравнивания.

```cpp
#define UB_RUNTIME_SETTINGS
#include <uButton.h>

uButton b(3);

void setup() {
    b.setDebTime(30);
    b.setHoldTime(1000);
    b.setStepPrd(200);
    b.setTimeout(5000);
}

void loop() {
    b.tick();
}
```

Для экономии RAM каждый интервал хранится в одном байте. Значения округляются вверх до ближайшего представимого значения, а при превышении диапазона ограничиваются максимумом. Все значения в таблице указаны в миллисекундах.

| Настройка | Шаг | Максимум | Дефайн по умолчанию | Рантайм по умолчанию |
|---|---:|---:|---:|---:|
| `UB_DEB_TIME` | 1 | 255 | 50 | 50 |
| `UB_HOLD_TIME` | 32 | 8160 | 600 | 608 |
| `UB_STEP_TIME` | 32 | 8160 | 400 | 416 |
| `UB_STEP_PRD` | 32 | 8160 | 200 | 224 |
| `UB_CLICK_TIME` | 32 | 8160 | 500 | 512 |
| `UB_TOUT_TIME` | 256 | 65280 | 3000 | 3072 |

- Геттеры доступны в обоих режимах и возвращают фактические интервалы
- Сеттеры доступны только при включённом `UB_RUNTIME_SETTINGS`
- `reset()` сбрасывает состояние кнопки, но не её настройки
- Настройки рекомендуется менять в состоянии покоя, поскольку новые интервалы применяются и к текущему ожиданию, а методы `pressFor()`, `holdFor()` и `stepFor()` используют текущие настройки
- Дефайны должны быть одинаковыми во всех единицах трансляции проекта

### Таймаут
Событие `timeout()` возникает автоматически после завершения взаимодействия с кнопкой. После кликов отсчёт начинается при переходе в `Clicks` (событие `hasClicks()`), после удержания - при завершении обработки `Release`. Новое нажатие во время ожидания отменяет текущий таймаут. После события `Timeout` кнопка переходит в `Idle` на следующем опросе.

По умолчанию таймаут составляет 3000 мс. Для отключения нужно задать `UB_TOUT_TIME 0` или вызвать `setTimeout(0)` при включённых рантайм-настройках.

`busy()` учитывает ожидание и само событие таймаута, а `busy(false)` позволяет проверить занятость кнопки без этих двух состояний.

Метод `timeout(ms)` позволяет получить событие таймаута на время меньшее, чем установленное в `UB_TOUT_TIME` или `setTimeout()`. Может пригодиться при отключенных рантайм настройках - можно задать общий таймаут большим, а кнопкам указать конкретный без хранения в RAM.

### Ограничения
- Таймеры состояний и возвращаемые значения методов `*For()`: 16 бит (до 65535 мс), при длительном удержании возможны переполнение и потеря точности после насыщения счётчика степов
- Интервалы в статическом режиме: до 65535 мс, кроме дебаунса
- Опрос должен выполняться регулярно, до переполнения соответствующего таймера
- Debounce: до 255 мс
- Clicks: до 15
- Steps: до 127
- Логика физической кнопки: active low (открытый коллектор)

### Классы
#### uButtonVirt
Класс виртуальной кнопки.

```cpp
// =============== СОСТОЯНИЕ ===============

enum State : uint8_t {
    Idle,          // простаивает [состояние]
    Press,         // нажатие [событие]
    Click,         // клик (отпущено до удержания) [событие]
    WaitHold,      // ожидание удержания [состояние]
    Hold,          // удержание [событие]
    ReleaseHold,   // отпущено до импульсов [событие]
    WaitStep,      // ожидание импульсов [состояние]
    Step,          // импульс [событие]
    WaitNextStep,  // ожидание следующего импульса [состояние]
    ReleaseStep,   // отпущено после импульсов [событие]
    Release,       // отпущено (в любом случае) [событие]
    WaitClicks,    // ожидание кликов [состояние]
    Clicks,        // клики [событие]
    WaitTimeout,   // ожидание таймаута [состояние]
    Timeout,       // таймаут [событие]
    SkipEvents,    // пропускает события [событие]
};
State getState();   // получить текущее состояние
void reset();       // сбросить состояние (принудительно закончить обработку)
void skipEvents();  // игнорировать все события до отпускания кнопки

// =============== СОБЫТИЯ ===============

// у всех событий кроме timeout есть перегрузка с аргументом uint8_t clicks
// функция вернёт true, если событие произошло и количество кликов совпадает

// кнопка нажата [событие]
bool press();
bool press(uint8_t clicks);

// клик по кнопке (отпущена без удержания) [событие]
bool click();
bool click(uint8_t clicks);

// кнопка была удержана (больше таймаута) [событие]
bool hold();
bool hold(uint8_t clicks);

// кнопка отпущена после удержания [событие]
bool releaseHold();
bool releaseHold(uint8_t clicks);

// импульсное удержание [событие]
bool step();
bool step(uint8_t clicks);

// кнопка отпущена после импульсного удержания [событие]
bool releaseStep();
bool releaseStep(uint8_t clicks);

// кнопка отпущена после удержания или импульсного удержания [событие]
bool releaseHoldStep();
bool releaseHoldStep(uint8_t clicks);

// кнопка отпущена (в любом случае) [событие]
bool release();
bool release(uint8_t clicks);

// зафиксировано несколько кликов [событие]
bool hasClicks();
bool hasClicks(uint8_t clicks);

// вышел таймаут после взаимодействия [событие]
bool timeout();

// вышел таймаут после взаимодействия с кнопкой (ms не более глобально заданного таймаута)
bool timeout(uint16_t ms);

// =============== СОСТОЯНИЯ ===============

// кнопка зажата (между press() и release()) [состояние]
bool pressing();
bool pressing(uint8_t clicks);

// кнопка удерживается (после hold()) [состояние]
bool holding();
bool holding(uint8_t clicks);

// кнопка удерживается (после step()) [состояние]
bool stepping();
bool stepping(uint8_t clicks);

// кнопка ожидает повторных кликов (между click() и hasClicks()) [состояние]
bool waiting();

// идёт обработка, withTimeout учитывает ожидание и событие таймаута [состояние]
bool busy(bool withTimeout = true);

// =============== ВРЕМЯ ===============

// время, которое кнопка удерживается (с начала нажатия), мс
uint16_t pressFor();

// кнопка удерживается дольше чем (с начала нажатия), мс [состояние]
bool pressFor(uint16_t ms);

// время, которое кнопка удерживается (с начала удержания), мс
uint16_t holdFor();

// кнопка удерживается дольше чем (с начала удержания), мс [состояние]
bool holdFor(uint16_t ms);

// время, которое кнопка удерживается (с начала степа), мс
uint16_t stepFor();

// кнопка удерживается дольше чем (с начала степа), мс [состояние]
bool stepFor(uint16_t ms);

// =============== ЗНАЧЕНИЯ ===============

// получить количество кликов
uint8_t getClicks();

// получить количество степов
uint8_t getSteps();

// =============== НАСТРОЙКИ ===============

// геттеры доступны всегда, возвращают фактическое время в мс
uint16_t getDebTime() const;
uint16_t getHoldTime() const;
uint16_t getStepTime() const;
uint16_t getStepPrd() const;
uint16_t getClickTime() const;
uint16_t getTimeout() const;

// сеттеры доступны при UB_RUNTIME_SETTINGS, время в мс
void setDebTime(uint16_t ms);
void setHoldTime(uint16_t ms);
void setStepTime(uint16_t ms);
void setStepPrd(uint16_t ms);
void setClickTime(uint16_t ms);
void setTimeout(uint16_t ms);

// =============== ОБРАБОТКА ===============

// вызвать, когда кнопка нажата в прерывании
void pressISR();

// обработка с антидребезгом, кнопка нажата - pressed true. Вернёт true при смене состояния
bool poll(bool pressed);

// обработка, кнопка нажата - pressed true. Вернёт true при смене состояния
bool pollRaw(bool pressed);
```

#### uButton
Класс `uButton` наследует `uButtonVirt`, автоматически инициализируя пин и отправляя данные с него в `poll` внутри `tick`. Сигнал кнопки активный низкий, т.е. при нажатии кнопка даёт LOW.

```cpp
// кнопка подключается на GND (open drain)
uButton(uint8_t pin, uint8_t mode = INPUT_PULLUP);

// вызывать в loop. Вернёт true при смене состояния
bool tick();

// опрос без дебаунса, вызывать в loop. Вернёт true при смене состояния
bool tickRaw();

// прочитать состояние кнопки
bool readButton();
```

#### uButtonMulti
Обработка нажатия двух кнопок `uButton` как третьей кнопки.

```cpp
bool tick(uButton& b0, uButton& b1);
```

## Примеры
### Демо
```cpp
#define UB_TOUT_TIME 2000
#include <uButton.h>

uButton b(3);

void setup() {
    Serial.begin(115200);
    Serial.println("start");
}

void loop() {
    if (b.tick()) {
        if (b.press()) Serial.println("Press");
        if (b.click()) Serial.println("Click");
        if (b.hold()) Serial.println("Hold");
        if (b.releaseHold()) Serial.println("ReleaseHold");
        if (b.step()) Serial.println("Step");
        if (b.releaseStep()) Serial.println("ReleaseStep");
        if (b.release()) Serial.println("Release");
        if (b.hasClicks()) Serial.print("Clicks: "), Serial.println(b.getClicks());

        if (b.timeout()) Serial.println("Timeout");

        switch (b.getState()) {
            // ...
        }
    }
}
```

### Две кнопки
```cpp
#include <uButtonMulti.h>

uButton b0(5);
uButton b1(6);
uButtonMulti b2;

void setup() {
    Serial.begin(115200);
}

void loop() {
    // опрос отдельных кнопок
    b0.tick();
    b1.tick();

    // опрос одновременного нажатия двух кнопок
    b2.tick(b0, b1);

    // обработка событий
    if (b0.click()) Serial.println("b0 click");
    if (b0.step()) Serial.println("b0 step");

    if (b1.click()) Serial.println("b1 click");
    if (b1.step()) Serial.println("b1 step");

    if (b2.click()) Serial.println("b0+b1 click");
    if (b2.step()) Serial.println("b0+b1 step");
}
```

<a id="versions"></a>

## Версии
- v1.0

<a id="install"></a>
## Установка
- Библиотеку можно найти по названию **uButton** и установить через менеджер библиотек в:
    - Arduino IDE
    - Arduino IDE v2
    - PlatformIO
- [Скачать библиотеку](https://github.com/GyverLibs/uButton/archive/refs/heads/main.zip) .zip архивом для ручной установки:
    - Распаковать и положить в *C:\Program Files (x86)\Arduino\libraries* (Windows x64)
    - Распаковать и положить в *C:\Program Files\Arduino\libraries* (Windows x32)
    - Распаковать и положить в *Документы/Arduino/libraries/*
    - (Arduino IDE) автоматическая установка из .zip: *Скетч/Подключить библиотеку/Добавить .ZIP библиотеку…* и указать скачанный архив
- Читай более подробную инструкцию по установке библиотек [здесь](https://alexgyver.ru/arduino-first/#%D0%A3%D1%81%D1%82%D0%B0%D0%BD%D0%BE%D0%B2%D0%BA%D0%B0_%D0%B1%D0%B8%D0%B1%D0%BB%D0%B8%D0%BE%D1%82%D0%B5%D0%BA)
### Обновление
- Рекомендую всегда обновлять библиотеку: в новых версиях исправляются ошибки и баги, а также проводится оптимизация и добавляются новые фичи
- Через менеджер библиотек IDE: найти библиотеку как при установке и нажать "Обновить"
- Вручную: **удалить папку со старой версией**, а затем положить на её место новую. "Замену" делать нельзя: иногда в новых версиях удаляются файлы, которые останутся при замене и могут привести к ошибкам!

<a id="feedback"></a>

## Баги и обратная связь
При нахождении багов создавайте **Issue**, а лучше сразу пишите на почту [alex@alexgyver.ru](mailto:alex@alexgyver.ru)  
Библиотека открыта для доработки и ваших **Pull Request**'ов!

При сообщении о багах или некорректной работе библиотеки нужно обязательно указывать:
- Версия библиотеки
- Какой используется МК
- Версия SDK (для ESP)
- Версия Arduino IDE
- Корректно ли работают встроенные примеры, в которых используются функции и конструкции, приводящие к багу в вашем коде
- Какой код загружался, какая работа от него ожидалась и как он работает в реальности
- В идеале приложить минимальный код, в котором наблюдается баг. Не полотно из тысячи строк, а минимальный код
