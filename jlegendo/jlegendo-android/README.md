# @jlegendo — Android slankiojantis meniu (peržiūros APK projektas)

Šis aplankas yra Android Studio projekto šaltinio kodas, o ne jau sukompiliuotas APK.
Jis paruoštas šiuolaikiniam Android telefonui, įskaitant Xiaomi 13T Pro (MIUI/HyperOS).

## Kas įgyvendinta
- Programėlės pavadinimas: `@jlegendo`.
- Paleidimo ekranas su vietiniu demonstraciniu KEY: `@tg.jlegendo`.
- Android leidimo „Rodyti virš kitų programų“ užklausa.
- Android 13+ pranešimų leidimo užklausa (leidimą galima atmesti; Android vis tiek gali rodyti FGS būseną sistemos užduočių skiltyje).
- Slankiojantis `J` burbulas: galima jį tempti pirštu; bakstelėjus atidaro arba paslepia meniu peržiūrą.
- Meniu peržiūros langą galima perkelti už viršutinės juostos; `×` jį uždaro.
- Originalūs C++ šaltiniai ir ekrano vaizdai išsaugoti `original-menu/` aplanke nepakeisti.

## Svarbios ribos
- Plaukiojantis meniu šiuo metu rodo originalaus meniu statinį ekrano vaizdą. Jo jungikliai, slankikliai ir kiti elementai dar nėra interaktyvūs.
- Tai nėra PUBG integracija: programa neskaito ir nekeičia žaidimo atminties, neteikia ESP, taikymosi ar kitų žaidimo funkcijų.
- KEY yra įrašytas programos kode. Tai tik vietinis demonstracinis užraktas, ne saugi autentifikacija; jo negalima laikyti slaptu.
- Android „rodyti virš kitų programų“ leidimas yra jautrus. Suteik jį tik programai, kurios šaltiniu pasitiki.

## APK sukūrimas
1. Kompiuteryje įdiek naujausią Android Studio.
2. Android Studio pasirink **Open** ir atidaryk šį `jlegendo-android` aplanką.
3. Leisk Gradle sinchronizacijai baigtis; įdiek Android SDK Platform 35, jei IDE paprašys.
4. Pasirink **Build → Build Bundle(s) / APK(s) → Build APK(s)**.
5. APK bus sukurtas `app/build/outputs/apk/debug/app-debug.apk`.
6. Perkelk APK į Xiaomi 13T Pro, atidaryk jį ir leisk diegti programas iš naudojamos failų tvarkyklės, jei Android to paprašys.

## Xiaomi 13T Pro (MIUI/HyperOS) nustatymai
1. Paleisk `@jlegendo`, įvesk KEY ir paspausk START.
2. Sistemos lange įjunk **Rodyti virš kitų programų** / **Display pop-up windows while running in the background** (pavadinimas gali skirtis pagal HyperOS versiją).
3. Grįžus į programą, jei prašoma, leisk pranešimus. Tada pasirodys slankiojantis `J` burbulas.
4. Jei HyperOS uždaro paslaugą fone, nustatymuose atverk programos informaciją ir baterijos taupymo nustatymuose pasirink **No restrictions**. Neįjunk automatinio paleidimo, jei tau jo nereikia.
5. Norėdamas sustabdyti burbulą, grįžk į programėlę ir sustabdyk ją per Android programų nustatymus arba pranešimų skiltį.

## Kompiliavimo aplinkos pastaba
Šiame kūrimo konteineryje nėra Android SDK, `android.jar`, Gradle ar `aapt2`, todėl čia negalėjau sugeneruoti ir patikrinti pasirašyto APK. Šaltinio projektas paruoštas kompiliuoti Android Studio aplinkoje.
