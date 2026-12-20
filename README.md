# Band Pilot · группа для соло и сочинения музыки

<img src="Assets/app-icon.png" align="right" width="96" alt="Иконка Band Pilot">

**Русский** · [English](README.en.md)

Генератор аккордов, мелодий и бэкингов для **рока, метала и блюза**.
Выбери тональность и стиль, включи группу и играй соло. Работает отдельно
или как инструмент AU/VST3 в DAW, без аккаунта и интернета.

**[Скачать Band Pilot 0.2 Live Band Beta 1](https://github.com/maximprokopchuk/BandPilot/releases/tag/v0.2.0-beta.1)** · [Первый бэкинг](#start) · [Звук группы](#sound) · [Открыть в DAW](#daw) · [Проекты и экспорт](#export) · [Решение проблем](#help)

## Скачать и установить

Выбери установщик для своей системы. **Приложение, плагины и все звуковые банки уже внутри.**

| Система | Прямая ссылка | Что установится |
|---|---|---|
| **macOS 11+, Apple Silicon и Intel** | **[Скачать PKG · 108 МБ](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-macOS-universal.pkg)** | Band Pilot.app, AU для Logic Pro, VST3 и звуковые банки |
| **Windows x64** | **[Скачать EXE · 83 МБ](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-win64.exe)** | Приложение в меню «Пуск», VST3 и звуковые банки |
| **Ubuntu 24.04 / Linux x86_64** | **[Скачать DEB · 71 МБ](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/band-pilot_0.2.0_amd64.deb)** | Приложение в меню программ, VST3 и звуковые банки |

Закрой Band Pilot и DAW перед установкой. На Mac открой PKG и выбери «Установить»;
на Windows запусти EXE; в Ubuntu открой DEB через менеджер пакетов.

Это бета: на Mac используется подпись ad hoc без нотариализации Apple,
на Windows — без подписи Authenticode. Система может запросить дополнительное подтверждение.
[Контрольные суммы SHA-256](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-SHA256SUMS.txt).

**[Послушать демо: рок → метал → блюз · WAV, 7 МБ](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-Rock-Metal-Blues.wav)**

<details>
<summary>Portable-версии, примеры и исходники</summary>

| Файл | Скачать |
|---|---|
| macOS, приложение + AU + VST3 без установщика | [Portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-macOS-universal-portable.zip) |
| Windows x64, приложение + VST3 без установщика | [Portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-win64-portable.zip) |
| Linux x64, приложение + VST3 без установщика | [Portable ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-linux-x64-portable.zip) |
| Проекты, MIDI и аудиопримеры трёх стилей | [Examples ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-Examples.zip) |
| Исходный код, звуковые банки и JUCE | [Source ZIP](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/BandPilot-0.2.0-Source.zip) |
| Отчёт о проверках | [Validation.txt](https://github.com/maximprokopchuk/BandPilot/releases/download/v0.2.0-beta.1/Validation.txt) |

В portable-версии сохраняй папку `Sound` рядом с приложением и плагинами, как она упакована.

</details>

<a id="start"></a>
## Первый бэкинг за минуту

![Band Pilot: тональность, аккорды, мелодия и микшер с русским интерфейсом](docs/Band-Pilot.png)

1. Выбери **тональность, лад, стиль, число тактов и BPM**.
2. Оставь **«Бэкинг для соло»** включённым и нажми **«Пуск»**.
   Ритм-гитара, бас и барабаны будут играть по кругу.
3. Нажми **«Новая гармония»**, чтобы попробовать другую последовательность.
   Выбери карточку такта и отредактируй корень и тип аккорда вручную.
4. Включи **«Закрепить аккорд»** для понравившихся тактов — они сохранятся при новой генерации.
5. Для сочинения мелодии выключи **«Бэкинг для соло»** и нажми **«Новая мелодия»**.
6. Настрой громкость инструментов внизу. Ноль отключает партию.
7. **«Сохранить WAV»** запишет один полный круг текущего микса, стерео 48 кГц / 24 бит.

Сейчас поддерживается размер **4/4**, один аккорд на такт, длина **4/8/12/16 тактов**
и темп **40–240 BPM**. Для полной блюзовой формы выбери 12 тактов.

Свою гитару слушай через RIFT, DAW или аппаратный процессор. В отдельном приложении
звуковое устройство выбирается через **Audio/MIDI Settings** в меню оболочки.

<a id="sound"></a>
## Звук группы

В **«Звук группы…»** можно выбрать усилитель, бас и установку независимо от стиля.
По умолчанию они переключаются автоматически:

| Стиль | Гитара | Бас | Барабаны |
|---|---|---|---|
| Рок | Crunch, аккордовые штрихи и стереодубли | Медиатор · Babyblue | DRS Studio |
| Метал | High Gain, квинты и приглушённая пульсация | Медиатор · Babyblue | Crocell Metal |
| Блюз | Clean, шаффл | Пальцы · Darkblack | DRS Brushes |

- **Гитара:** 122 записи FreePats с разными атаками и дублями.
- **Бас:** 120 записей Karoryfer Darkblack и Babyblue.
- **Барабаны:** 360 подготовленных позиций DrumGizmo с динамикой, разными ударами и переходами.
- Тарелки и комнатный хвост продолжают звучать на границе цикла.
- Все банки включены; RIFT и Groove Pilot устанавливать для работы Band Pilot не требуется.

Приглушённые гитарные штрихи получаются обработкой открытых нот; отдельной записи
пальм-мьюта пока нет. Встроенный усилитель использует перегруз и фильтры.

<a id="daw"></a>
## Где открыть в DAW

Band Pilot — **инструмент** с собственным звуком и генератором партий.

| DAW | Как открыть |
|---|---|
| Logic Pro | Software Instrument track → AU Instruments → Band Pilot → Band Pilot |
| REAPER | FX на дорожке → поиск **Band Pilot** → инструмент VST3 или AU на Mac |
| Ableton Live | Browser → Plug-ins → VST3 → Band Pilot |

Включи **«Темп и пуск из DAW»**, чтобы группа следовала темпу и транспорту проекта.
Ручные **«Пуск»** и **«Стоп»** переключают её на внутренний транспорт.
Для возврата к синхронизации включи галочку снова. Пробел работает, когда фокус
клавиатуры у основного окна; в DAW это зависит от хоста.

На Mac установщик размещает приложение в `/Applications/Band Pilot.app`,
AU — в `/Library/Audio/Plug-Ins/Components/Band Pilot.component`,
VST3 — в `/Library/Audio/Plug-Ins/VST3/Band Pilot.vst3`.
В Windows VST3 находится в `C:\Program Files\Common Files\VST3\Band Pilot.vst3`,
в Linux — в `/usr/lib/vst3/Band Pilot.vst3`.

<a id="export"></a>
## Сохранение и MIDI

**«Сохранить»** создаёт проект `.bpilot` с аккордами, закреплением, настройками генерации,
миксом и выбранными звуками. **«Открыть»** также читает старые `.hpilot`.
Состояние плагина сохраняется и в проекте DAW.

**«Сохранить WAV»** учитывает текущий слышимый микс. Для бэкинга без мелодии
оставь **«Бэкинг для соло»** включённым.

**«Экспорт MIDI»** необязателен: сохрани все четыре партии отдельными дорожками
или одну выбранную. Каналы: ритм-гитара — 1, мелодия — 2, бас — 3, барабаны GM — 10.
В файле есть темп, размер и маркеры аккордов. MIDI включает и выключенные партии,
в том числе мелодию в режиме бэкинга. Его можно назначить своим инструментам,
включая Groove Pilot. Автоматического обмена между плагинами пока нет.

<a id="help"></a>
## Если что-то не работает

| Ситуация | Что проверить |
|---|---|
| Нет звука | Нажми «Пуск», подними громкость нужных инструментов и проверь устройство вывода в Audio/MIDI Settings или DAW. |
| Плагин не появился | Перезапусти DAW после установки и выполни её штатное сканирование AU/VST3. |
| Не слышно мелодию | Выключи «Бэкинг для соло» и проверь регулятор «Мелодия». |
| Не найден звуковой банк | В portable-пакете сохрани папку `Sound` рядом с приложением; для обычной установки используй полный установщик. |
| Слышно группу, но свою гитару — нет | Вход гитары слушается отдельно через RIFT, DAW или процессор; Band Pilot не записывает и не обрабатывает DI. |

Версия остаётся бета. Сборки и автоматические проверки прошли на macOS, Windows
и Linux, включая загрузку VST3; AU дополнительно проверен через нативный хост.
Ручные сессии в Logic, REAPER и Ableton пока не проверены.
Пока нет ручного piano roll, импорта MIDI, куплетов/припевов, смены размера и аудиовхода.

## Для разработчиков и кредиты

[Сборка и проверки](docs/BUILD.md) · [Источники звуков и лицензии](Sound/NOTICE.md)

Код — AGPL-3.0-only. Гитара FreePats и бас Karoryfer — CC0.
Барабаны DRSKit/CrocellKit от DrumGizmo.org и Crocell, адаптированные для Groove Pilot
и Band Pilot, — CC BY 4.0. В [Sound/NOTICE.md](Sound/NOTICE.md) есть источники,
изменения и подпись для кредитов опубликованной музыки.
