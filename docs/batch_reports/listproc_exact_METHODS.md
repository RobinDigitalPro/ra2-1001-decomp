# RA2 1.001 — OwnerDraw::List_Proc

De twee wijzigingen in [list_proc.patch](list_proc.patch) reconstrueren alle 14.526 bytes van `List_Proc` vanaf VA `0x005EE640`. De patch is toegepast op een schone kopie van [commit 48989bd6e4](https://github.com/RobinDigitalPro/ra2-1001-decomp/commit/48989bd6e4). Zowel de uitgangsversie als de gepatchte versie is gecompileerd met de headers uit die commit. [Volledige C++-bron](ListProc_latest.cpp) en [meetgegevens met hashes](verification.json).

| Meting over List_Proc | Gepubliceerde lp17 | Met beide wijzigingen |
|---|---:|---:|
| Afwijkende bytes buiten relocaties | 36 | 0 |
| Afwijkende bytes na invullen van de doeladressen | 43 | 0 |
| ISD2 | 14 | 0 |
| ISD2 per klasse (slot / structuur / register) | 1 / 12 / 1 | 0 / 0 / 0 |
| Overeenkomende tabeldoelen | 36/36 | 36/36 |
| Aanroepen | 272 | 272 |

## Welke bronkeuzes het verschil maakten

1. In de specialisatie van `ArrayList<OwnerDraw::CellData>::replace` krijgt de index een lokale kopie vóór de controle op een lege lijst. Vervolgens wordt deze kopie begrensd en gebruikt voor beide celadressen. Daarmee vielen de 33 gekoppelde verschilbytes in OD_SETCELL op hun plaats. In de gecontroleerde tussenversie bleven tien bytes in WM_PAINT over.
2. WM_PAINT bewaart de afmetingen van de surface in `Rect dim(0, 0, width, height)`, met de bestaande getters als argumenten. De afbeeldingsrechthoek leest vervolgens `dim.Width` en `dim.Height`. Daarmee genereert VC6 ook de juiste instructies voor de verticale centrering. De oorspronkelijke volgorde van de uitgevoerde getteraanroepen is in de bytes terug te zien.

Beide bronkeuzes zijn in de patch als `STEERING` gemarkeerd. De patch bewaart de bestaande `strlen`, bevat uitsluitend C++ en gebruikt de ongewijzigde VC6-compiler. Bytegelijkheid bewijst wat deze bron genereert. De oorspronkelijke spelling van de verloren bron blijft onbekend.

## Hoe het resultaat is gecontroleerd

De verificatie bouwde eerst een i386-proefobject met de gecontroleerde CL.EXE en MSPDB60.DLL. Voor de eindmeting zijn COFF-relocaties uit het gecompileerde object opgelost op de oorspronkelijke adressen. Alle symbolen werden opgelost. De resulterende bytes zijn rechtstreeks vergeleken met het functiebereik in GAME.EXE. Beide SHA-256-hashes zijn `b40fd5c19b949b02e817d25a2d2ca698c2ceb580e4278d37061fe3f85ed3c435`. Ook de twee uitlijnbytes na dat bereik zijn in beide bestanden `90 90`.

Alle 264 andere gemeten functies in de gepubliceerde compilatie-eenheid behouden hun objectbytes en relocaties ten opzichte van de gelijktijdig gebouwde lp17. Een afzonderlijke herbouw met de eerdere lokale set headers leverde dezelfde exacte List_Proc op met 277 ongewijzigde overige functies. Die aantallen horen bij verschillende compilatie-eenheden. De verificatie betreft deze functie op haar originele linkadres en de neveneffecten binnen ownrdraw.cpp. Een volledige herlink van GAME.EXE valt buiten deze meting.

## Herhalen

Op een checkout van de genoemde commit kan de patch met `git apply --check` worden gecontroleerd en met `git apply` worden toegepast. Voor een herhaling binnen deze werkruimte bouwt [publish_listproc_exact.py](../../handler_comparison/w1_insert_width_context/github_lp16_20261202/setsel_index/publish_listproc_exact.py) beide versies opnieuw uit het bewaarde bronarchief en controleert ze tegen de lokale referentie. Gebruik de meegeleverde Python-omgeving met Capstone. De exacte compilerhashes, vlaggen, bronhashes en bouwlocatie staan in het meetbestand.

## Les voor volgende functies

Een juiste instructiereeks op één plek verkleinde de zoekruimte. Een tweedimensionale maat in een Point2D herstelde lokaal alle 40 onderzochte bytes, maar gaf elders andere registerkeuzes. Het verschil tussen die kandidaat en de variant met Rect maakte de levensduur en groepering van de afmetingen tot een toetsbare bronhypothese. De volledige functievergelijking met opgeloste relocaties besliste welke vorm behouden kon worden.

Compare historical source pairs and C2 operand-sort traces in OD_SETCELL. Moving the bounded index definition before the empty guard repaired all 33 linked differences there. A Point2D reproduced the 40-byte WM_PAINT window but disturbed global allocation. A zero-origin Rect preserved the required local and global allocation.
