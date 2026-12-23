# GoldSrc Audio Effects для Unreal Engine 4.27

Плагин переносит DSP из GoldSrc DSP для FL Studio/VST3 в Unreal Engine. Включает 29 пресетов `env_sound`, реверберацию, delay, amplitude modulation, release/Alpha 0.52, эмуляцию 44100/22050/11025 Гц, mono, 8/16 bit и dither.

## Установка

1. Закройте редактор и скопируйте каталог `GoldSrcAudio` в `Plugins/` своего UE 4.27 проекта.
2. Для сборки нужен Visual Studio 2019 с Desktop development with C++ — версия toolchain, поддерживаемая UE 4.27.
3. Сгенерируйте project files из `.uproject`, соберите проект и включите **GoldSrc Audio Effects** в **Edit > Plugins > Audio**, если он не включился автоматически.

## Trigger Box

1. Создайте **Sound Submix** через **Content Browser > Sounds > Mix > Sound Submix**.
2. Назначьте его в поле **Submix** тем Sound Wave/Sound Cue, которые должны обрабатываться. Подмикс без назначенного источника звука сам ничего не услышит.
3. Добавьте на уровень **Gold Src Audio Trigger** (наследник обычного Trigger Box) и настройте его размер.
4. В **GoldSrc > Routing > Target Submix** выберите созданный подмикс.
5. Выберите пресет в **GoldSrc > Effect**. Для ручной настройки включите **Override Room Parameters**.
6. Настройте **Fade In Time**, **Fade Out Time** и **Only Player Pawns**.

Эффект включается, когда локальный игрок входит в зону, и выключается после выхода. Если **Only Player Pawns** выключен, зону активирует любой перекрывающий actor. Можно также вызывать **Activate Effect**, **Deactivate Effect**, **Apply Effect Settings** и **Set Target Submix** из Blueprint.

Важно: это listener-based зона. Обрабатывается весь звук, уже направленный в выбранный подмикс, пока слушатель находится внутри; источники не переназначаются автоматически по их координатам.

## Отдельный submix effect

Можно создать **Sounds > Effects > Submix Effect Preset**, выбрать **Gold Src Submix Effect Preset** и добавить его в **Submix Effect Chain** вручную, без триггера. Параметр **Amount** управляет силой эффекта, **Wet Mix** — балансом обработанного и исходного сигнала.

Стереоканалы проходят через GoldSrc DSP. Дополнительные каналы многоканального submix сохраняются без обработки. При использовании нескольких триггеров на одном подмиксе их эффекты образуют последовательную цепочку.

## Проверка сборки

Плагин успешно собран на Unreal Engine 4.27 с Visual Studio 2019 в конфигурациях **UE4Editor** и **Win64 Development Game**. DSP дополнительно прошёл 696 автономных тестовых конфигураций.

## Лицензия

GPL-3.0-or-later. Исходные уведомления сохранены в `LICENSE` и `LICENSE-MIT`.
