#pragma once
// Spruch des Tages: ein Spruch für jeden Kalendertag (Index 0 = 1. Januar, 59 = 29. Februar).
// Traditionelle deutsche Sprichwörter und Bauernregeln (gemeinfrei) und eigene Sprüche.
// Erzeugt mit sprueche.py - bitte dort ändern.
const char* const SPRUECHE[366] = {
  "Frohes neues Jahr! Auf 365 gute Tage.",   // 01.01.
  "Neues Jahr, neues Glück.",   // 02.01.
  "Morgenstund hat Gold im Mund.",   // 03.01.
  "Übung macht den Meister.",   // 04.01.
  "Gut Ding will Weile haben.",   // 05.01.
  "Dreikönigsabend hell und klar, verspricht ein gutes Weinjahr.",   // 06.01.
  "Aller Anfang ist schwer.",   // 07.01.
  "Ende gut, alles gut.",   // 08.01.
  "Ohne Fleiß kein Preis.",   // 09.01.
  "Wer rastet, der rostet.",   // 10.01.
  "Rom wurde auch nicht an einem Tag erbaut.",   // 11.01.
  "Was du heute kannst besorgen, das verschiebe nicht auf morgen.",   // 12.01.
  "Lachen ist die beste Medizin.",   // 13.01.
  "Geteilte Freude ist doppelte Freude.",   // 14.01.
  "Geteiltes Leid ist halbes Leid.",   // 15.01.
  "Der Weg ist das Ziel.",   // 16.01.
  "Steter Tropfen höhlt den Stein.",   // 17.01.
  "Wo ein Wille ist, ist auch ein Weg.",   // 18.01.
  "In der Ruhe liegt die Kraft.",   // 19.01.
  "An Fabian und Sebastian fängt der rechte Winter an.",   // 20.01.
  "Eile mit Weile.",   // 21.01.
  "Kleinvieh macht auch Mist.",   // 22.01.
  "Viele Köche verderben den Brei.",   // 23.01.
  "Reden ist Silber, Schweigen ist Gold.",   // 24.01.
  "Pauli Bekehr - halb Winter hin, halb Winter her.",   // 25.01.
  "Wer A sagt, muss auch B sagen.",   // 26.01.
  "Hunde, die bellen, beißen nicht.",   // 27.01.
  "Der frühe Vogel fängt den Wurm.",   // 28.01.
  "Besser spät als nie.",   // 29.01.
  "Einem geschenkten Gaul schaut man nicht ins Maul.",   // 30.01.
  "Wer zuletzt lacht, lacht am besten.",   // 31.01.
  "Lügen haben kurze Beine.",   // 01.02.
  "Ist's zu Lichtmess mild und rein, wird's ein langer Winter sein.",   // 02.02.
  "Hochmut kommt vor dem Fall.",   // 03.02.
  "Ordnung ist das halbe Leben.",   // 04.02.
  "Probieren geht über Studieren.",   // 05.02.
  "Kommt Zeit, kommt Rat.",   // 06.02.
  "Was lange währt, wird endlich gut.",   // 07.02.
  "Aus Fehlern wird man klug.",   // 08.02.
  "Man lernt nie aus.",   // 09.02.
  "Wer nicht wagt, der nicht gewinnt.",   // 10.02.
  "Der Apfel fällt nicht weit vom Stamm.",   // 11.02.
  "Gleich und gleich gesellt sich gern.",   // 12.02.
  "Gegensätze ziehen sich an.",   // 13.02.
  "Valentinstag! Sag heute jemandem, dass du ihn magst.",   // 14.02.
  "Liebe geht durch den Magen.",   // 15.02.
  "Ehrlich währt am längsten.",   // 16.02.
  "Vorfreude ist die schönste Freude.",   // 17.02.
  "Doppelt genäht hält besser.",   // 18.02.
  "Wie man in den Wald hineinruft, so schallt es heraus.",   // 19.02.
  "Ein Spatz in der Hand ist besser als eine Taube auf dem Dach.",   // 20.02.
  "Klein, aber oho!",   // 21.02.
  "Die Nacht zu Petri Stuhl zeigt an, was wir noch vierzig Tage für Wetter han.",   // 22.02.
  "Zeit ist Geld.",   // 23.02.
  "Matthias bricht's Eis, hat er keins, so macht er eins.",   // 24.02.
  "Wer suchet, der findet.",   // 25.02.
  "Kleider machen Leute.",   // 26.02.
  "Stille Wasser sind tief.",   // 27.02.
  "Die Hoffnung stirbt zuletzt.",   // 28.02.
  "Schalttag! Ein Tag geschenkt - mach was Besonderes draus.",   // 29.02.
  "Neue Besen kehren gut.",   // 01.03.
  "Der Klügere gibt nach.",   // 02.03.
  "Jeder ist seines Glückes Schmied.",   // 03.03.
  "Alte Liebe rostet nicht.",   // 04.03.
  "Ausnahmen bestätigen die Regel.",   // 05.03.
  "Not macht erfinderisch.",   // 06.03.
  "Morgen ist auch noch ein Tag.",   // 07.03.
  "Weltfrauentag - Danke an alle starken Frauen!",   // 08.03.
  "Es ist noch kein Meister vom Himmel gefallen.",   // 09.03.
  "Gesagt, getan.",   // 10.03.
  "Viele Wege führen nach Rom.",   // 11.03.
  "Wissen ist Macht.",   // 12.03.
  "Hunger ist der beste Koch.",   // 13.03.
  "Eine Hand wäscht die andere.",   // 14.03.
  "Was sich liebt, das neckt sich.",   // 15.03.
  "Kleine Geschenke erhalten die Freundschaft.",   // 16.03.
  "Auf Regen folgt Sonnenschein.",   // 17.03.
  "Nach dem Essen sollst du ruhn oder tausend Schritte tun.",   // 18.03.
  "Ist's am Josefstag schön, kann's nur gut weitergehen.",   // 19.03.
  "Frühlingsanfang! Die Tage werden länger als die Nächte.",   // 20.03.
  "Ein Apfel am Tag hält den Doktor fern.",   // 21.03.
  "Früh übt sich, wer ein Meister werden will.",   // 22.03.
  "Unverhofft kommt oft.",   // 23.03.
  "Ein gutes Gewissen ist ein sanftes Ruhekissen.",   // 24.03.
  "Mariä Verkündigung kommen die Schwalben wiederum.",   // 25.03.
  "Wer den Pfennig nicht ehrt, ist des Talers nicht wert.",   // 26.03.
  "Schuster, bleib bei deinen Leisten.",   // 27.03.
  "Wo gehobelt wird, da fallen Späne.",   // 28.03.
  "Man soll den Tag nicht vor dem Abend loben.",   // 29.03.
  "Bescheidenheit ist eine Zier.",   // 30.03.
  "Handwerk hat goldenen Boden.",   // 31.03.
  "April, April! Heute lieber nicht alles glauben.",   // 01.04.
  "Erst die Arbeit, dann das Vergnügen.",   // 02.04.
  "Das Auge isst mit.",   // 03.04.
  "Der Ton macht die Musik.",   // 04.04.
  "Vertrauen ist gut, Kontrolle ist besser.",   // 05.04.
  "Andere Länder, andere Sitten.",   // 06.04.
  "Ein Bild sagt mehr als tausend Worte.",   // 07.04.
  "Die Zeit heilt alle Wunden.",   // 08.04.
  "Die Axt im Haus erspart den Zimmermann.",   // 09.04.
  "Über Geschmack lässt sich nicht streiten.",   // 10.04.
  "Jeder Topf findet seinen Deckel.",   // 11.04.
  "Man muss das Eisen schmieden, solange es heiß ist.",   // 12.04.
  "Wer im Glashaus sitzt, sollte nicht mit Steinen werfen.",   // 13.04.
  "Was der Bauer nicht kennt, das isst er nicht.",   // 14.04.
  "Wer die Wahl hat, hat die Qual.",   // 15.04.
  "Ein voller Bauch studiert nicht gern.",   // 16.04.
  "Spare in der Zeit, so hast du in der Not.",   // 17.04.
  "Glück im Spiel, Pech in der Liebe.",   // 18.04.
  "Was ich nicht weiß, macht mich nicht heiß.",   // 19.04.
  "Wer zuerst kommt, mahlt zuerst.",   // 20.04.
  "Langsam, aber sicher.",   // 21.04.
  "Einmal ist keinmal.",   // 22.04.
  "Georg und Markus drohen oft noch Arges - der April macht, was er will.",   // 23.04.
  "Aller guten Dinge sind drei.",   // 24.04.
  "Mit Speck fängt man Mäuse.",   // 25.04.
  "Abwarten und Tee trinken.",   // 26.04.
  "Der Teufel steckt im Detail.",   // 27.04.
  "Man soll die Feste feiern, wie sie fallen.",   // 28.04.
  "Bange machen gilt nicht.",   // 29.04.
  "Regen in der Walpurgisnacht hat stets ein gutes Jahr gebracht.",   // 30.04.
  "Der Mai ist gekommen, die Bäume schlagen aus!",   // 01.05.
  "Es ist nicht alles Gold, was glänzt.",   // 02.05.
  "Morgen, morgen, nur nicht heute, sagen alle faulen Leute.",   // 03.05.
  "Gut gekaut ist halb verdaut.",   // 04.05.
  "Lachen ist gesund.",   // 05.05.
  "Ein jeder kehre vor seiner eigenen Tür.",   // 06.05.
  "Wie gewonnen, so zerronnen.",   // 07.05.
  "Hinterher ist man immer schlauer.",   // 08.05.
  "Totgesagte leben länger.",   // 09.05.
  "Rede wenig, aber wahr.",   // 10.05.
  "Die Eisheiligen kommen: Mamertus macht den Anfang.",   // 11.05.
  "Pankraz, Servaz, Bonifaz machen erst dem Sommer Platz.",   // 12.05.
  "Servaz bringt oft noch Frost - Pflanzen lieber noch drinnen lassen.",   // 13.05.
  "Vor Bonifaz kein Sommer, nach der Sophie kein Frost.",   // 14.05.
  "Die kalte Sophie macht alles hie. Ab morgen darf gepflanzt werden!",   // 15.05.
  "Erst denken, dann handeln.",   // 16.05.
  "Vorsicht ist die Mutter der Porzellankiste.",   // 17.05.
  "Viele Hände, schnelles Ende.",   // 18.05.
  "Einigkeit macht stark.",   // 19.05.
  "Durch Schaden wird man klug.",   // 20.05.
  "Alles hat seine Zeit.",   // 21.05.
  "Wer langsam geht, kommt auch ans Ziel.",   // 22.05.
  "Das Glück ist mit den Tüchtigen.",   // 23.05.
  "Humor ist, wenn man trotzdem lacht.",   // 24.05.
  "Der Appetit kommt beim Essen.",   // 25.05.
  "Jede Reise beginnt mit dem ersten Schritt.",   // 26.05.
  "Lieber ein Licht anzünden, als über die Dunkelheit klagen.",   // 27.05.
  "Tritt ein, bring Glück herein.",   // 28.05.
  "Wer Wind sät, wird Sturm ernten.",   // 29.05.
  "Selbst ist die Frau - und der Mann.",   // 30.05.
  "Kopf hoch, auch wenn der Hals dreckig ist.",   // 31.05.
  "Das Leben ist kein Ponyhof.",   // 01.06.
  "Ein Unglück kommt selten allein - ein Glück zum Glück auch nicht.",   // 02.06.
  "Wer A sagt, darf auch mal Pause sagen.",   // 03.06.
  "Gelegenheit macht Diebe - und manchmal auch Freunde.",   // 04.06.
  "Getretener Quark wird breit, nicht stark.",   // 05.06.
  "Was nicht passt, wird passend gemacht.",   // 06.06.
  "Gegessen wird, was auf den Tisch kommt.",   // 07.06.
  "Wie's Wetter am Medardustag, so bleibt es sechs Wochen danach.",   // 08.06.
  "Kleine Sünden bestraft der liebe Gott sofort.",   // 09.06.
  "Wo Rauch ist, ist auch Feuer.",   // 10.06.
  "Der Mensch denkt, Gott lenkt.",   // 11.06.
  "Die dümmsten Bauern haben die dicksten Kartoffeln.",   // 12.06.
  "Arbeit adelt.",   // 13.06.
  "Wer nichts weiß, muss alles glauben.",   // 14.06.
  "Eigener Herd ist Goldes wert.",   // 15.06.
  "Kein Mensch ist eine Insel.",   // 16.06.
  "Lieber arm dran als Arm ab.",   // 17.06.
  "Ein Freund in der Not ist Gold wert.",   // 18.06.
  "Eile mit Weile - aber trödel nicht.",   // 19.06.
  "Wer schweigt, stimmt zu.",   // 20.06.
  "Sommeranfang! Der längste Tag des Jahres - genieß das Licht.",   // 21.06.
  "Kommt Rat, kommt Tat.",   // 22.06.
  "Heute ist ein guter Tag für einen guten Tag.",   // 23.06.
  "Vor Johanni bitt um Regen, nachher kommt er ungelegen.",   // 24.06.
  "Ein Glas Wasser trinken - deine Zellen sagen danke.",   // 25.06.
  "Kurz aufstehen, strecken, weiter geht's!",   // 26.06.
  "Wie das Wetter am Siebenschläfertag, so es sieben Wochen bleiben mag.",   // 27.06.
  "Pause machen ist auch Arbeit - für den Kopf.",   // 28.06.
  "Lächle! Ich mach's auch.",   // 29.06.
  "Du schaffst das. Ich glaub an dich!",   // 30.06.
  "Heute schon gelobt worden? Dann jetzt: Gut gemacht!",   // 01.07.
  "Regnet's an Mariä Heimsuchung, regnet's vierzig Tage lang.",   // 02.07.
  "Ein kleiner Schritt ist auch ein Schritt.",   // 03.07.
  "Fenster auf, frische Luft rein!",   // 04.07.
  "Ruf mal wieder jemanden an, den du magst.",   // 05.07.
  "Tief einatmen. Und aus. Besser, oder?",   // 06.07.
  "Sei heute einmal besonders nett zu dir selbst.",   // 07.07.
  "Fehler sind der Beweis, dass du es versuchst.",   // 08.07.
  "Erledigt ist besser als perfekt.",   // 09.07.
  "Eins nach dem anderen.",   // 10.07.
  "Kaffee oder Tee? Hauptsache warm.",   // 11.07.
  "Wer viel sitzt, darf auch mal tanzen.",   // 12.07.
  "Augen vom Bildschirm - kurz in die Ferne schauen.",   // 13.07.
  "Heute schon gelacht?",   // 14.07.
  "Mach dir eine Liste. Und hak was ab!",   // 15.07.
  "Schreib eine Sache auf, die heute gut war.",   // 16.07.
  "Du bist nicht allein - ich bin auch noch da.",   // 17.07.
  "Gute Ideen kommen beim Spazierengehen.",   // 18.07.
  "Manchmal ist Nichtstun genau richtig.",   // 19.07.
  "Mut tut gut.",   // 20.07.
  "Einfach mal anfangen.",   // 21.07.
  "Freundlichkeit ist ansteckend.",   // 22.07.
  "Heute ist der Tag für eine kleine Überraschung.",   // 23.07.
  "Danke sagen macht glücklich - probier's aus.",   // 24.07.
  "Ist es hell am Jakobstag, viel Früchte man erwarten mag.",   // 25.07.
  "Grübeln hilft nicht, Machen schon.",   // 26.07.
  "Wer lacht, hat mehr vom Tag.",   // 27.07.
  "Neugier ist der Anfang von allem.",   // 28.07.
  "Deine Pflanzen haben auch Durst.",   // 29.07.
  "Zeit für einen Snack? Obst zählt doppelt.",   // 30.07.
  "Kopfhörer auf, Lieblingslied an.",   // 31.07.
  "Aufräumen befreit - fang mit einer Schublade an.",   // 01.08.
  "Schreib jemandem eine nette Nachricht.",   // 02.08.
  "Das Beste kommt noch.",   // 03.08.
  "Nicht aufgeben - Pac-Man frisst auch Punkt für Punkt.",   // 04.08.
  "Auch Raketen starten mit einem Countdown.",   // 05.08.
  "Jede Minute zählt - ich zeig sie dir.",   // 06.08.
  "Heute ist ein guter Tag, um etwas Neues zu lernen.",   // 07.08.
  "Ein Spaziergang am Mittag wirkt Wunder.",   // 08.08.
  "Nimm dir fünf Minuten nur für dich.",   // 09.08.
  "Laurentius heiter und gut, einen schönen Herbst verheißen tut.",   // 10.08.
  "Was würdest du heute tun, wenn du keine Angst hättest?",   // 11.08.
  "Gute Laune ist auch eine Entscheidung.",   // 12.08.
  "Heute nichts verschieben - nur eine Sache.",   // 13.08.
  "Bleib neugierig!",   // 14.08.
  "Hat unsre Frau gut Wetter, wenn sie zum Himmel fährt, gewiss sie guten Wein beschert.",   // 15.08.
  "Kleine Freuden sind auch Freuden.",   // 16.08.
  "Lob dich heute mal selbst.",   // 17.08.
  "Gemeinsam lachen verbindet.",   // 18.08.
  "Sei heute der Grund, warum jemand lächelt.",   // 19.08.
  "Wasser marsch - trink was!",   // 20.08.
  "Dein Rücken freut sich über eine gerade Haltung.",   // 21.08.
  "Hast du heute schon Sonne getankt?",   // 22.08.
  "Ein Buch, eine Decke, ein Tee - perfekt.",   // 23.08.
  "Wie Bartholomäus sich hält, so ist der ganze Herbst bestellt.",   // 24.08.
  "Plane heute etwas, auf das du dich freust.",   // 25.08.
  "Die Welt ist voller Wunder. Schau hin!",   // 26.08.
  "Nicht alles muss heute fertig werden.",   // 27.08.
  "Mach's wie ich: einfach mal blinzeln.",   // 28.08.
  "Schritt für Schritt kommst du an.",   // 29.08.
  "Glück ist selbst gemacht.",   // 30.08.
  "Freu dich auf den Feierabend!",   // 31.08.
  "Ist Ägidius ein heller Tag, ich dir schönen Herbst ansag.",   // 01.09.
  "Singen macht froh - auch unter der Dusche.",   // 02.09.
  "Ausprobieren ist besser als Grübeln.",   // 03.09.
  "Ruhe bewahren und Tee trinken.",   // 04.09.
  "Kleine Pause, große Wirkung.",   // 05.09.
  "Ein Ja zu dir ist manchmal ein Nein zu anderen.",   // 06.09.
  "Sei geduldig mit dir.",   // 07.09.
  "Du bist besser, als du denkst.",   // 08.09.
  "Lass los, was du nicht ändern kannst.",   // 09.09.
  "Heute zählt.",   // 10.09.
  "Die beste Zeit ist jetzt.",   // 11.09.
  "Hör auf dein Bauchgefühl.",   // 12.09.
  "Schlaf ist eine Superkraft - geh heute früh ins Bett.",   // 13.09.
  "Bewegung bringt den Kopf in Schwung.",   // 14.09.
  "Mach heute etwas zum ersten Mal.",   // 15.09.
  "Kreativität beginnt mit einem leeren Blatt.",   // 16.09.
  "Wer fragt, gewinnt.",   // 17.09.
  "Zuhören ist ein Geschenk.",   // 18.09.
  "Ein Kompliment am Tag - verteile es!",   // 19.09.
  "Lachen verbindet mehr als Kabel.",   // 20.09.
  "Ich hab heute schon dreimal gelächelt. Und du?",   // 21.09.
  "Herbstanfang! Zeit für Tee, Kerzen und bunte Blätter.",   // 22.09.
  "Alles wird gut. Und wenn nicht, ist es noch nicht das Ende.",   // 23.09.
  "Frische Luft, frische Ideen.",   // 24.09.
  "Heute ist ein Geschenk - pack es aus!",   // 25.09.
  "Ich bin klein, aber ich freu mich riesig, dass du da bist.",   // 26.09.
  "Gönn dir was Schönes.",   // 27.09.
  "Du hast heute schon viel geschafft.",   // 28.09.
  "Wenn Michaeli Wind von Nord und Ost, so folgt ein harter Winter mit viel Frost.",   // 29.09.
  "Mach mal Pause - ich pass auf die Uhr auf.",   // 30.09.
  "Der Kühlschrank ruft? Erst ein Glas Wasser.",   // 01.10.
  "Zähne zusammenbeißen ist gut - lächeln ist besser.",   // 02.10.
  "Tag der Deutschen Einheit - gemeinsam sind wir stark.",   // 03.10.
  "Heute schon Danke gesagt?",   // 04.10.
  "Wer sich bewegt, bleibt in Bewegung.",   // 05.10.
  "Schau mal aus dem Fenster - was siehst du?",   // 06.10.
  "Gute Gedanken, guter Tag.",   // 07.10.
  "Heute: weniger müssen, mehr wollen.",   // 08.10.
  "Das Leben ist zu kurz für schlechten Kaffee.",   // 09.10.
  "Nicht jeder Tag ist gut, aber in jedem steckt etwas Gutes.",   // 10.10.
  "Ein bisschen Chaos gehört dazu.",   // 11.10.
  "Kleine Erfolge feiern!",   // 12.10.
  "Heute ist Superheldentag. Umhang optional.",   // 13.10.
  "Dein Lächeln steht dir gut.",   // 14.10.
  "Mit Humor geht alles leichter.",   // 15.10.
  "Auf Sankt Gallentag muss jeder Apfel in seinen Sack.",   // 16.10.
  "Atme. Du machst das gut.",   // 17.10.
  "Spiel mal wieder etwas - einfach so.",   // 18.10.
  "Wolken ziehen vorüber.",   // 19.10.
  "Nach dem Regen kommt ein Regenbogen.",   // 20.10.
  "Sammle Momente, nicht Dinge.",   // 21.10.
  "Lass dich heute überraschen.",   // 22.10.
  "Ein Nickerchen kann Wunder wirken.",   // 23.10.
  "Gute Musik macht gute Laune.",   // 24.10.
  "Heute ist ein guter Tag zum Aufräumen - im Kopf.",   // 25.10.
  "Freu dich über Kleinigkeiten.",   // 26.10.
  "Fang mit dem Schwierigsten an - danach wird's leicht.",   // 27.10.
  "Simon und Juda hängen an die Stauden Schnee.",   // 28.10.
  "Einfach mal machen - könnte ja gut werden.",   // 29.10.
  "Was du liebst, lass wachsen.",   // 30.10.
  "Süßes oder Saures! Heute ist Halloween.",   // 31.10.
  "Allerheiligen bringt oft den Nachsommer.",   // 01.11.
  "Hast du heute schon etwas Neues entdeckt?",   // 02.11.
  "Ich glaub, heute wird's gut.",   // 03.11.
  "Kleine Taten, große Wirkung.",   // 04.11.
  "Erzähl heute jemandem einen Witz.",   // 05.11.
  "Weniger ist manchmal mehr.",   // 06.11.
  "Sei mutig, sei du.",   // 07.11.
  "Durchatmen, weitermachen.",   // 08.11.
  "Glück ist, wenn der Akku voll ist.",   // 09.11.
  "Erholung ist kein Luxus.",   // 10.11.
  "Ist um Martini der Baum schon kahl, macht der Winter keine Qual. Helau und Alaaf!",   // 11.11.
  "Mach was draus!",   // 12.11.
  "Heute ist ein Tag zum Lächeln.",   // 13.11.
  "Wer träumt, plant schon ein bisschen.",   // 14.11.
  "Ein Tag ohne Neugier ist ein verschenkter Tag.",   // 15.11.
  "Heute einfach mal pünktlich Feierabend machen.",   // 16.11.
  "Mach eine Sache, auf die du morgen stolz bist.",   // 17.11.
  "Gute Freunde sind wie Sterne - man sieht sie nicht immer, aber sie sind da.",   // 18.11.
  "Ein warmes Getränk ist eine kleine Umarmung.",   // 19.11.
  "Wer gut zu sich ist, kann gut zu anderen sein.",   // 20.11.
  "Lieber eine Frage zu viel als ein Fehler zu viel.",   // 21.11.
  "Gib nicht auf - der Knoten platzt bestimmt.",   // 22.11.
  "Fröhlichkeit ist die beste Uniform.",   // 23.11.
  "Einmal tief durchlüften - Kopf und Zimmer.",   // 24.11.
  "Wie's um Katharina trüb oder rein, so wird auch der nächste Februar sein.",   // 25.11.
  "Heute zählt jeder kleine Fortschritt.",   // 26.11.
  "Vergiss nicht zu essen. Ich erinnere dich gern.",   // 27.11.
  "Ein freundliches Wort wärmt drei Wintermonate.",   // 28.11.
  "Wer pflanzt, glaubt an morgen.",   // 29.11.
  "Andreasschnee tut Korn und Weizen weh.",   // 30.11.
  "Das erste Türchen ist offen - die Adventszeit beginnt!",   // 01.12.
  "Das Glück liegt oft auf dem Weg, nicht am Ziel.",   // 02.12.
  "Mach heute jemandem eine Freude.",   // 03.12.
  "Barbaratag: Kirschzweige ins Wasser - zu Weihnachten blühen sie.",   // 04.12.
  "Was du gibst, kommt zurück.",   // 05.12.
  "Stiefel geputzt? Heute ist Nikolaus!",   // 06.12.
  "Lass den Tag gut ausklingen.",   // 07.12.
  "Morgen ist ein neuer Versuch.",   // 08.12.
  "Ich bin stolz auf dich.",   // 09.12.
  "Nimm's leicht.",   // 10.12.
  "Ein Lachen verbindet schneller als jedes WLAN.",   // 11.12.
  "Pausen machen produktiv.",   // 12.12.
  "Sankt Luzia - ein Licht in der dunklen Zeit.",   // 13.12.
  "Ein gutes Gespräch ist wie ein Spaziergang für die Seele.",   // 14.12.
  "Du darfst auch mal nein sagen.",   // 15.12.
  "Hab einen wunderbaren Tag!",   // 16.12.
  "Heute ist dein Tag.",   // 17.12.
  "Kleiner Tipp: Wasser trinken, Schultern locker, lächeln.",   // 18.12.
  "Was zählt, ist der nächste Schritt.",   // 19.12.
  "Beginne den Tag mit einem Lächeln.",   // 20.12.
  "Winteranfang! Die längste Nacht - ab morgen wird es wieder heller.",   // 21.12.
  "Mach dein Ding.",   // 22.12.
  "Bleib, wie du bist - aber trink mehr Wasser.",   // 23.12.
  "Frohe Weihnachten! Schöne Stunden mit deinen Liebsten.",   // 24.12.
  "Frohe Weihnachten! Heute darf genascht werden.",   // 25.12.
  "Zweiter Weihnachtstag - Zeit für Ruhe und Reste.",   // 26.12.
  "Freude teilen verdoppelt sie.",   // 27.12.
  "Nichts ist so beständig wie der Wandel.",   // 28.12.
  "Mit Geduld und Spucke fängt man eine Mucke.",   // 29.12.
  "Wer Gutes tut, dem wird Gutes getan.",   // 30.12.
  "Silvester! Danke für das Jahr - auf ein gutes neues!",   // 31.12.
};

// Tage mit festem Spruch (Feiertage, Bauernregeln): Bit i = Tag-Index i
const uint8_t SP_FIXED[46] = {0x23, 0x00, 0x08, 0x01, 0x01, 0x10, 0x50, 0x08, 0x08, 0xC0, 0x10, 0x08, 0x00, 0x00, 0x02, 0x03, 0xF8, 0x00, 0x00, 0x80, 0x00, 0x90, 0x84, 0x00, 0x00, 0x40, 0x00, 0x40, 0x08, 0x10, 0x10, 0x00, 0x00, 0x02, 0x11, 0x00, 0x02, 0x20, 0x03, 0x08, 0x00, 0xC2, 0x14, 0x08, 0xC8, 0x21};
const uint16_t SP_FIXED_COUNT = 52;
