![Flame Story · CoopChaos](docs/cover.png)

<div align="center">

<a href="https://github.com/k4d3in0sl4v/FlameStory-COOP">COOP</a> &nbsp; / &nbsp; <a href="https://github.com/k4d3in0sl4v/FlameStory-CoopHub">CoopHub</a> &nbsp; / &nbsp; <a href="https://github.com/k4d3in0sl4v/FlameStory-CoopSave">CoopSave</a> &nbsp; / &nbsp; <b>CoopChaos</b>

</div>

# Flame Story · CoopChaos

Синхронізовані ефекти для кооперативної гри. Хост керує сеансом хаосу, а учасники отримують події через SA:COOP.

**[Завантажити всі 4 моди](https://github.com/k4d3in0sl4v/FlameStory-COOP/raw/refs/heads/main/downloads/FlameStory-Suite-0.3.zip)** &nbsp; · &nbsp; [Лише CoopChaos](https://github.com/k4d3in0sl4v/FlameStory-CoopChaos/raw/refs/heads/main/downloads/FlameStory-CoopChaos.zip) &nbsp; · &nbsp; [Контрольні суми](downloads/SHA256SUMS.txt)

> **Сумісність** · Windows x86 · Flame Story 1.7 · SA:COOP 0.3.5 · протокол 67

## Встановлення

Для першого встановлення виберіть **усі 4 моди**. Окремий ZIP призначений для оновлення компонента. Меню потребує MoonLoader з Lua 5.1, CoopHub, CoopSave і CoopChaos одночасно.

Закрийте гру, зробіть резервну копію й розпакуйте ZIP у папку з `gta-sa.exe` на кожному ПК. 

## Як користуватися

1. Підключіть усіх учасників до сервера й відкрийте вкладку хаосу через **CoopHub** або **F10** за стандартних налаштувань.
2. На боці хоста виберіть ефекти та інтервал, потім запустіть сеанс.
3. Якщо ефекти не збігаються, перевірте версії бібліотеки на всіх ПК та запис `channel 249 registered` у `CoopChaos/status.log`.

[Переглянути український каталог ефектів](install/CoopChaos/Effects-UA.tsv) · [Реалізація ефектів](src/effects.h)

---

[Файли для гри](install/) · [Вихідний код](src/) · [Архів першої публікації](archive/)
