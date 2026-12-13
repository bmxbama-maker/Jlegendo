// Generated from recovered/labels.json and recovered/trace.json. UTF-8.
static const char* const label[55][3] = {
    {"绘制", "ESP", "Отрисовка"}, // 0
    {"功能", "Features", "Функции"}, // 1
    {"拾取", "Loot", "Лут"}, // 2
    {"加速", "Speed", "Скорость"}, // 3
    {"设置", "Settings", "Настройки"}, // 4
    {"骨骼", "Skeleton", "Скелет"}, // 5
    {"信息", "Info", "Инфо"}, // 6
    {"射线", "Snaplines", "Линии"}, // 7
    {"人数", "Player count", "Счётчик"}, // 8
    {"预警", "Alert", "Тревога"}, // 9
    {"附近有敌人！！！", "ENEMIES NEARBY!!!", "ВРАГИ РЯДОМ!!!"}, // 10
    {"物资", "Items", "Предметы"}, // 11
    {"忽略人机", "Ignore bots", "Игнор ботов"}, // 12
    {"忽略队友", "Ignore teammates", "Игнор союзников"}, // 13
    {"美化", "Skins", "Скины"}, // 14
    {"广角", "Wide FOV", "Широкий FOV"}, // 15
    {"解锁帧率", "Unlock FPS", "Разблок. FPS"}, // 16
    {"总判断类型", "Aim assist mode", "Режим помощи"}, // 17
    {"探头", "Peek", "Пик"}, // 18
    {"蹲下", "Crouch", "Присед"}, // 19
    {"拾取范围", "Loot range", "Радиус лута"}, // 20
    {"保刀", "Melee protect", "Защита ножа"}, // 21
    {"自动拾取", "Auto loot", "Автолут"}, // 22
    {"拾取距离", "Loot distance", "Дист. лута"}, // 23
    {"保刀距离", "Melee distance", "Дист. ножа"}, // 24
    {"拾取模式", "Loot mode", "Режим лута"}, // 25
    {"存包", "To bag", "В рюкзак"}, // 26
    {"存加密", "To crate", "В сейф"}, // 27
    {"装备", "Equip", "Надеть"}, // 28
    {"加速", "Speed boost", "Ускорение"}, // 29
    {"追击", "Chase", "Преследование"}, // 30
    {"加速速度", "Boost amount", "Сила ускорения"}, // 31
    {"档位", "Gear", "Передача"}, // 32
    {"爬坡高度", "Step height", "Высота шага"}, // 33
    {"转向速度", "Turn speed", "Скорость поворота"}, // 34
    {"-1为强锁，值越大转向越快", "-1 = hard lock; higher = faster turn", "-1 = жёсткий лок; больше = быстрее"}, // 35
    {"语言", "Language", "Язык"}, // 36
    {"防录屏/截屏", "Hide from capture", "Скрыть от записи"}, // 37
    {"等待翻译...", "Waiting for translation...", "Ожидание перевода..."}, // 38
    {"自动翻译", "Auto translate", "Автоперевод"}, // 39
    {"翻译窗口大小", "Translate window size", "Размер окна перевода"}, // 40
    {"翻译窗口不透明度", "Translate window opacity", "Непрозрачность окна перевода"}, // 41
    {"保存配置", "Save settings", "Сохранить"}, // 42
    {"配置已保存", "Settings saved", "Настройки сохранены"}, // 43
    {"保存失败：游戏目录未就绪", "Save failed: storage not ready", "Ошибка: хранилище недоступно"}, // 44
    {"保存失败：无法写入配置文件", "Save failed: cannot write file", "Ошибка: не удалось записать файл"}, // 45
    {"未找到已保存的配置", "No saved settings found", "Сохранённых настроек нет"}, // 46
    {"加载失败：游戏目录未就绪", "Load failed: storage not ready", "Ошибка загрузки: хранилище недоступно"}, // 47
    {"配置文件为空或无效", "Settings file empty or invalid", "Файл настроек пуст или повреждён"}, // 48
    {"公告加载中...", "Loading notice...", "Загрузка объявления..."}, // 49
    {"公告加载失败", "Failed to load notice", "Не удалось загрузить объявление"}, // 50
    {"请输入卡密...", "Enter license key...", "Введите ключ..."}, // 51
    {"粘贴卡密", "Paste key", "Вставить ключ"}, // 52
    {"登录验证", "Sign in", "Войти"}, // 53
    {"验证中...", "Verifying...", "Проверка..."}, // 54
};
static const char* const languages[3] = {"中文", "English", "Русский"};
struct NavRect {float x,y,r,b;};
constexpr NavRect nav[5]={
    {12.00f, 159.08f, 167.00f, 200.88f},
    {12.00f, 207.48f, 167.00f, 249.28f},
    {12.00f, 255.88f, 167.00f, 297.68f},
    {12.00f, 304.28f, 167.00f, 346.08f},
    {12.00f, 352.68f, 167.00f, 394.48f},
};
template<class Widgets> void renderTab(Widgets& w,int tab){
    switch(tab){
    case 0: // Отрисовка
        w.toggle(5); // Скелет
        w.toggle(6); // Инфо
        w.toggle(7); // Линии
        w.toggle(8); // Счётчик
        w.toggle(9); // Тревога
        w.toggle(11); // Предметы
        w.toggle(12); // Игнор ботов
        w.toggle(13); // Игнор союзников
        break;
    case 1: // Функции
        w.toggle(14); // Скины
        w.toggle(15); // Широкий FOV
        w.toggle(39); // Автоперевод
        if(w.on(39)) w.slider(40, 50.0, 200.0, "%.0f%%"); // Размер окна перевода
        if(w.on(39)) w.slider(41, 20.0, 100.0, "%.0f%%"); // Непрозрачность окна перевода
        w.button(16); // Разблок. FPS
        w.space();
        w.separator();
        w.space();
        w.text(17); // Режим помощи
        w.segments(18, 19); // Пик
        break;
    case 2: // Лут
        w.toggle(20); // Радиус лута
        w.toggle(21); // Защита ножа
        w.toggle(22); // Автолут
        w.space();
        w.slider(23, 2.6, 30.0, "%.1fm"); // Дист. лута
        w.slider(24, 5.0, 100.0, "%.0fm"); // Дист. ножа
        w.space();
        w.separator();
        w.space();
        w.text(25); // Режим лута
        w.segments(26, 28); // В рюкзак
        break;
    case 3: // Скорость
        w.toggle(29); // Ускорение
        w.toggle(30); // Преследование
        w.space();
        w.slider(31, 0.0, 200.0, "%.0f"); // Сила ускорения
        w.slider(32, 4.0, 16.0, "%.0f"); // Передача
        w.slider(33, 0.45, 3.0, "%.2f"); // Высота шага
        w.slider(34, -1.0, 128.0, "%.0f"); // Скорость поворота
        w.hint(35); // -1 = жёсткий лок; больше = быстрее
        break;
    case 4: // Настройки
        w.text(36); // Язык
        w.languages();
        w.space();
        w.toggle(37); // Скрыть от записи
        w.space();
        w.separator();
        w.space();
        w.button(42); // Сохранить
        break;
    }
}
