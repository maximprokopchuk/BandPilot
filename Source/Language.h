#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <atomic>
#include <unordered_map>

namespace bandUI {
inline juce::File preferenceFile() {
    auto root = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory);
   #if JUCE_MAC
    root = root.getChildFile("Application Support");
   #endif
    return root.getChildFile("Band Pilot/language.txt");
}

// This is an editor preference. It is never stored in projects or host automation.
inline std::atomic<bool>& preference() {
    static std::atomic<bool> value{preferenceFile().loadFileAsString().trim() == "ru"};
    return value;
}
inline bool russian() { return preference().load(); }
inline void setRussian(bool enabled, bool save = true) {
    preference().store(enabled);
    if (save) {
        auto file = preferenceFile();
        if (file.getParentDirectory().createDirectory().wasOk())
            file.replaceWithText(enabled ? "ru" : "en");
    }
}
struct Caption { const char* english; const char* russian; };
inline constexpr Caption captions[] {
    {"Intro", "Вступление"},
    {"Verse", "Куплет"},
    {"Pre-chorus", "Предприпев"},
    {"Chorus", "Припев"},
    {"Bridge", "Бридж"},
    {"Solo", "Соло"},
    {"Outro", "Концовка"},
    {"Custom section", "Своя часть"},
    {"Idea", "Идея"},
    {"No fingering", "Нет аппликатуры"},
    {"Custom tuning · ", "Свой строй · "},
    {" · bar ", " · такт "},
    {" · repeat ", " · повтор "},
    {" · next loop", " · новый круг"},
    {"Selected · not applied", "Выбран · ещё не применён"},
    {"Saved · ", "Сохранённая · "},
    {" strings", " стр."},
    {"Applied to guitar", "Применена к гитаре"},
    {"Suggested shape", "Рекомендуемая форма"},
    {"Shape ", "Вариант "},
    {" strings · ", " стр. · "},
    {"position ", "позиция "},
    {"open", "открытые"},
    {"Ready to apply", "Выбран для применения"},
    {"Click to compare", "Нажми, чтобы сравнить"},
    {"NOW", "СЕЙЧАС"},
    {"REVIEW", "РАЗБОР"},
    {"NEXT →", "ДАЛЕЕ →"},
    {"THEN →", "ПОТОМ →"},
    {"Playing: ", "Играет: "},
    {"Review: ", "Разбор: "},
    {"Pick a bar in the idea…", "Ручной выбор такта идеи…"},
    {"No complete shape fits this tuning and range.", "В выбранном строе и диапазоне нет полной аппликатуры."},
    {"Selected shape ", "Выбран вариант "},
    {". Preview or apply it.", ". Прослушай или примени его."},
    {"The main shape is already in use.", "Крупная схема уже применяется к гитаре."},
    {"The main shape is a suggestion. Apply it to use it on guitar.", "Крупная схема рекомендована. Кнопка применит её к гитаре."},
    {"Follow playback", "Следить за музыкой"},
    {"← Shapes", "← Варианты"},
    {"Shapes →", "Варианты →"},
    {"Apply to guitar", "Применить к гитаре"},
    {"Preview shape", "Прослушать вариант"},
    {"Idea · bar ", "Идея · такт "},
    {"More shapes for this chord · x muted, o open", "Другие аппликатуры текущего аккорда · x — заглушить, o — открытая"},
    {"Power chord · no third", "Пауэр · без терции"},
    {"Major triad", "Мажорное трезвучие"},
    {"Minor triad", "Минорное трезвучие"},
    {"Diminished triad", "Уменьшённое трезвучие"},
    {"Augmented triad", "Увеличенное трезвучие"},
    {"Suspended · no third", "Sus · без терции"},
    {"Added ninth", "Аккорд с add9"},
    {"Added sixth", "Аккорд с добавленной 6"},
    {"Ninth chord", "Нонаккорд"},
    {"Seventh chord", "Септаккорд"},
    {"New idea ready. Your song sections are intact.", "Новая идея готова. Секции песни сохранены."},
    {"New melody over the same chords. Your song sections are intact.", "Новый мотив поверх текущих аккордов. Секции песни сохранены."},
    {"Tuning updated. The current melody stays the same. The next one will use this range.", "Строй применён к разбору. Мелодия сохранена; новая генерация учтёт диапазон."},
    {" strings", " струн"},
    {"BAR ", "ТАКТ "},
    {"WAV · song", "WAV · песня"},
    {"WAV · idea", "WAV · идея"},
    {"MIDI · song", "MIDI · песня"},
    {"MIDI · idea", "MIDI · идея"},
    {"Add to song…", "Добавить в песню…"},
    {"Limit reached. A song can have 32 sections and 256 bars including repeats.", "Предел: 32 секции и 256 тактов с повторами."},
    {"Idea added as ", "Идея добавлена как "},
    {". Generating new music will keep this section.", ". Новая генерация эту секцию не изменит."},
    {"Edit exceeds the limit of 32 sections or 256 bars.", "Не удалось изменить: предел 32 секции / 256 тактов."},
    {"All parts (4 tracks)", "Все партии (4 дорожки)"},
    {"Save idea or song as MIDI", "Сохранить MIDI выбранной идеи / песни"},
    {"MIDI saved with parts and section markers.", "MIDI сохранён с партиями и маркерами частей."},
    {"Could not save MIDI.", "Не удалось сохранить MIDI."},
    {"Save the current idea or song", "Сохранить выбранную идею / всю песню"},
    {"Rendering the current mix to WAV…", "Записываю WAV выбранной идеи / всей песни…"},
    {"Auto by style", "Авто по стилю"},
    {"Fingerstyle · Darkblack", "Пальцами · Darkblack"},
    {"Pick · Babyblue", "Медиатор · Babyblue"},
    {"Guitar / amp", "Гитара / усилитель"},
    {"Bass", "Бас"},
    {"Drums", "Барабаны"},
    {"WAV saved with the current mix at 48 kHz / 24 bit.", "WAV сохранён: выбранная идея / вся песня, текущий микс, 48 кГц / 24 бит."},
    {"Could not save WAV.", "Не удалось сохранить WAV."},
    {"Playing…", "Играет…"},
    {"Play", "Пуск"},
    {"Create", "Создать"},
    {"Explore", "Разобрать"},
    {"Song", "Песня"},
    {"Melody · score and TAB", "Мелодия · ноты и TAB"},
    {"Chords · fingerings", "Аккорды · аппликатуры"},
    {"Major", "Мажор"},
    {"5 · power chord", "5 · пауэр-аккорд"},
    {"Rock", "Рок"},
    {"Metal", "Метал"},
    {"Blues", "Блюз"},
    {"Full song", "Песня целиком"},
    {"Add at least one section to your song first.", "Сначала добавь хотя бы одну секцию в песню."},
    {"Custom…", "Свой…"},
    {"Enter notes on the left starting with string 1, then click Apply tuning.", "Ноты каждой струны вводятся слева, от первой струны. Нажми «Применить строй»."},
    {"New harmony", "Новая гармония"},
    {"New melody", "Новая мелодия"},
    {"Band sound…", "Звук группы…"},
    {"Chord shapes →", "Аппликатуры аккорда →"},
    {"Save the current parts as a section. You can then generate a new idea.", "Сохранить текущие партии как отдельную часть. После этого можно генерировать следующую идею."},
    {"Choose a tuning for melody and chords. Select Custom to enter individual notes.", "Строй для мелодии и аппликатур аккордов. Свободный ввод нот — кнопка «Свой…»."},
    {"Mute melody", "Бэкинг без мелодии"},
    {"Follow DAW transport", "Темп и пуск из DAW"},
    {"Lock chord", "Закрепить аккорд"},
    {"Stop", "Стоп"},
    {"Save", "Сохранить"},
    {"Save project with song sections", "Сохранить проект с секциями песни"},
    {"Project and all sections saved.", "Проект и все секции сохранены."},
    {"Could not save the project.", "Не удалось сохранить проект."},
    {"Open", "Открыть"},
    {"Open project", "Открыть проект"},
    {"Project opened.", "Проект открыт."},
    {"Unsupported or damaged project.", "Неподдерживаемый или повреждённый проект."},
    {"New idea created from your settings. Song sections are intact.", "Новая идея создана по настройкам. Песня сохранена."},
    {"Save the score for this idea", "Сохранить партитуру текущей идеи"},
    {"Score saved.", "Партитура текущей идеи сохранена."},
    {"Could not save the score. MusicXML requires notes at or above C0.", "Не удалось сохранить партитуру. MusicXML требует ноты не ниже C0."},
    {"The part changed. Enable Follow playback and choose a shape again.", "Партия изменилась. Включи «Следить за музыкой» и выбери вариант заново."},
    {"Shape applied to the saved section. The current idea is intact.", "Аппликатура применена к сохранённой секции песни. Текущая идея сохранена."},
    {"The chord changed. Select the bar and shape again.", "Аккорд изменился. Выбери актуальный такт и вариант."},
    {"Shape applied to the rhythm guitar in this idea.", "Аппликатура применена к ритм-гитаре текущей идеи."},
    {"Editing a copy. Use Update from idea to change the song.", "Открыта копия секции. Изменения попадут в песню кнопкой «Обновить секцию»."},
    {"Section updated from the current idea.", "Выбранная секция обновлена текущей идеей."},
    {" · copy", " · копия"},
    {"Auto", "Авто"},
    {"Interface scale. Auto fits the window to the available screen.", "Масштаб интерфейса. Авто помещает окно в доступную область экрана."},
    {"Create an idea → choose chord shapes → add a section to your song.", "Создай идею → выбери аппликатуры → добавь как часть песни."},
    {"Ideas · Chords · Songs", "Идеи · Аккорды · Песни"},
    {"IDEA TUNING · 6 / 7 / 8 STRINGS", "СТРОЙ ИДЕИ · 6 / 7 / 8 СТРУН"},
    {"KEY", "ТОНАЛЬНОСТЬ"},
    {"MODE", "ЛАД"},
    {"STYLE", "СТИЛЬ"},
    {"BARS", "ТАКТОВ"},
    {"GLOBAL TEMPO · BPM", "ОБЩИЙ ТЕМП · BPM"},
    {"MELODY DENSITY", "ПЛОТНОСТЬ МЕЛОДИИ"},
    {"Copy: ", "Копия: "},
    {"Current idea", "Текущая идея"},
    {"CHORDS · select a bar", "АККОРДЫ ТЕКУЩЕЙ ИДЕИ · выбери такт"},
    {"CHORD IN BAR ", "АККОРД В ТАКТЕ "},
    {"MELODY · preview", "МЕЛОДИЯ · предпросмотр"},
    {"BUILD A SONG", "СОБИРАЕМ ПЕСНЮ"},
    {"Like the idea? Add it as a verse, intro or chorus.", "Понравилась идея? Добавь её как куплет, вступление или припев."},
    {"Generate the next part whenever you like. Saved sections stay in your song.", "Генерируй следующую часть свободно: уже добавленные секции сохраняются."},
    {"RHYTHM GUITAR", "РИТМ-ГИТАРА"},
    {"MELODY", "МЕЛОДИЯ"},
    {"BASS", "БАС"},
    {"DRUMS", "БАРАБАНЫ"},
    {"PLAYBACK AND EXPORT", "ПРОИГРЫВАНИЕ И ЭКСПОРТ"},
    {"Loop to tonic", "Круг к следующей тонике"},
    {"Resolve to tonic", "Разрешение в тонику"},
    {"Open ending", "Открытый финал"},
    {"Stepwise", "Плавная"},
    {"Balanced", "Сбалансированная"},
    {"Leaps", "Со скачками"},
    {"Low", "Низкий"},
    {"Middle", "Средний"},
    {"High", "Высокий"},
    {"Subgenre", "Поджанр"},
    {"Mood", "Настроение"},
    {"Phrase ending", "Окончание фразы"},
    {"Melody motion", "Движение мелодии"},
    {"Melody register", "Регистр мелодии"},
    {"Chord complexity", "Сложность аккордов"},
    {"Tension", "Напряжение"},
    {"Borrowing", "Заимствования"},
    {"Higher values add more sevenths and extensions. Locked chords stay in place.", "Чем выше значение, тем чаще используются септаккорды и расширения. Закреплённые аккорды сохраняются."},
    {"Affects chord choices and the chance of chromatic notes when borrowing is enabled.", "Меняет гармонические предпочтения и вероятность хроматического цвета при разрешённых заимствованиях."},
    {"At zero, all new chords stay in the selected mode. Increase to allow borrowed chords and secondary dominants.", "0 — новые аккорды строго в выбранном ладу. Более высокие значения допускают модальные заимствования и вторичные доминанты."},
    {"Subgenre shapes the harmony and the rhythms of the guitar, bass and drums.", "Поджанр меняет гармонические предпочтения и ритмику гитары, баса и барабанов."},
    {"Range of the next melody within the current tuning and fret limits.", "Диапазон новой мелодии с учётом выбранного строя и доступных ладов."},
    {"No sevenths", "Без септаккордов"},
    {"Tonic pedal", "Педаль на тонике"},
    {"Exclude seventh chords from new harmonies. Locked chords stay in place.", "Исключить септаккорды из новой гармонии; закреплённые вручную аккорды сохраняются."},
    {"Keep the root of each new chord on the tonic.", "Оставлять корни новых аккордов на тонике."},
    {"Generate from settings", "Создать по настройкам"},
    {"Generate harmony and melody using these settings. Saved song sections stay in place.", "Создать новую гармонию и мелодию по этим настройкам. Добавленные в песню секции сохраняются."},
    {"Register", "Регистр"},
    {"Minor", "Минор"},
    {"Dorian", "Дорийский"},
    {"Mixolydian", "Миксолидийский"},
    {"Harmonic minor", "Гармонический минор"},
    {"Lydian", "Лидийский"},
    {"Phrygian", "Фригийский"},
    {"Locrian", "Локрийский"},
    {"Melodic minor", "Мелодический минор"},
    {"Neutral", "Нейтрально"},
    {"Bright", "Светло"},
    {"Melancholic", "Меланхолично"},
    {"Dark", "Мрачно"},
    {"Heroic", "Героически"},
    {"Airy", "Воздушно"},
    {"Tense", "Напряжённо"},
    {"Sound bank missing. Install the full Band Pilot package.", "Не найден звуковой банк. Установи полный пакет Band Pilot."},
    {"Select a note in the score. Double-click to hear it.", "Выбери ноту в партитуре. Двойной щелчок — прослушать."},
    {" · string ", " · струна "},
    {" · fret ", " · лад "},
    {" · finger ", " · палец "},
    {" · outside tuning or range", " · вне выбранного строя / диапазона"},
    {"Enter E4, D2, F#1 or MIDI 0–127.", "Нота: E4, D2, F#1 или MIDI 0–127."},
    {"Tuning presets", "Пресеты строя"},
    {"Open strings", "Открытые струны"},
    {"Follow playhead", "Следить за игрой"},
    {"Apply tuning", "Применить строй"},
    {"Preview note", "Послушать ноту"},
    {"Enter notes from string 1.\nTuning changes the TAB. New melodies\nuse the available frets.", "Свои ноты: от 1-й струны.\nСтрой меняет TAB. Новая мелодия\nучитывает доступные лады."},
    {"Custom tuning", "Свой строй"},
    {"TUNING · presets or custom notes", "СТРОЙ · пресеты или свои ноты"},
    {"STRINGS", "СТРУН"},
    {"MAX FRET", "МАКС. ЛАД"},
    {"POSITION", "ПОЗИЦИЯ"},
    {"SCORE + TAB · finger numbers below the tab", "НОТЫ + TAB · палец указан под табулатурой"},
    {" bars × ", " такт. × "},
    {"Bars ", "Такты "},
    {"Playing · ", "Играет · "},
    {"Section name", "Название секции"},
    {"Section repeats", "Повторения секции"},
    {"Add current idea…", "Добавить текущую идею…"},
    {"Open in editor", "Открыть в редакторе"},
    {"Play from here", "Играть отсюда"},
    {"Update from idea", "Обновить секцию из идеи"},
    {"Duplicate", "Сделать копию"},
    {"Delete", "Удалить"},
    {"Up", "Вверх"},
    {"Down", "Вниз"},
    {"Open a saved section as the current idea. Click Update from idea to apply edits to the song.", "Открыть сохранённую секцию как текущую идею. Музыка в песне изменится только после «Обновить секцию из идеи»."},
    {"Replace this section with the current idea, keeping its position, name and repeats.", "Заменить музыку выбранной секции текущей идеей, сохранив её место, название и повторения."},
    {"Save this idea as an intro, verse, chorus or another section.", "Сохранить текущую идею отдельной частью песни: вступлением, куплетом, припевом и т. д."},
    {"Play the song starting from this section.", "Начать проигрывание песни с выбранной секции."},
    {"Limit of 32 sections or 256 bars reached. Remove a section or reduce repeats.", "Достигнут предел: 32 секции или 256 тактов. Удали секцию или уменьши число повторений."},
    {"Section order", "Порядок секций"},
    {" / 32 sections · ", " / 32 секций · "},
    {" / 256 bars", " / 256 тактов"},
    {"Your song starts here", "Здесь будет твоя песня"},
    {"Write a phrase on the Create tab\nand add it as a verse, intro or chorus.", "Создай фразу на вкладке «Создать»\nи добавь её как куплет, вступление или припев."},
    {"Saved section", "Сохранённая секция"},
    {"Select a section on the left to rename it, change repeats or edit its music.", "Выбери часть слева, чтобы изменить её название, повторения или открыть музыку в редакторе."},
    {"Section ", "Секция "},
    {"Repeats", "Повторения"},
    {"Open in editor now", "Открыта в редакторе"},
    {"Saved copy", "Сохранённая копия"},
    {"Section sounds saved · ", "Звуки секции сохранены · "},
    {"Generating music updates only the current idea.\nSaved sections change when you update them.", "Новая генерация меняет только текущую идею.\nСекции песни сохраняются до явного обновления."},
};
inline juce::String translated(const juce::String& s) {
    struct Dictionary {
        std::unordered_map<juce::String, juce::String> toEnglish, toRussian;
        Dictionary() {
            for (const auto& pair : captions) {
                auto en = juce::String::fromUTF8(pair.english);
                auto ru = juce::String::fromUTF8(pair.russian);
                toEnglish.emplace(ru, en);
                toRussian.emplace(en, ru);
            }
        }
    };
    static const Dictionary dictionary;
    const auto& map = russian() ? dictionary.toRussian : dictionary.toEnglish;
    auto it = map.find(s);
    return it != map.end() ? it->second : s;
}
inline juce::String text(const char* s) { return translated(juce::String::fromUTF8(s)); }
}

namespace bandUI {
// Only captions are translated. Editable text and section names belong to the musician.
inline void relabel(juce::Component& component) {
    using namespace juce;
    component.setTitle(translated(component.getTitle()));
    if (auto* client = dynamic_cast<SettableTooltipClient*>(&component))
        client->setTooltip(translated(client->getTooltip()));
    if (dynamic_cast<TextEditor*>(&component) || dynamic_cast<Slider*>(&component)) return;
    if (auto* box = dynamic_cast<ComboBox*>(&component)) {
        const auto id = box->getSelectedId();
        auto caption = translated(box->getText());
        for (int i = 0; i < box->getNumItems(); ++i)
            box->changeItemText(box->getItemId(i), translated(box->getItemText(i)));
        if (id > 0) box->setSelectedId(id, dontSendNotification);
        else box->setText(caption, dontSendNotification);
        return;
    }
    if (auto* b = dynamic_cast<Button*>(&component))
        b->setButtonText(translated(b->getButtonText()));
    if (auto* l = dynamic_cast<Label*>(&component))
        l->setText(translated(l->getText()), dontSendNotification);
    for (auto* child : component.getChildren()) relabel(*child);
}
}
