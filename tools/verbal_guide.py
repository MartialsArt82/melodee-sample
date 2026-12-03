#!/usr/bin/env python3
"""Build the self-contained illustrated German handbook from actual renderer images."""
from pathlib import Path
from html import escape
import base64
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Image, Table, TableStyle, PageBreak
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib import colors
from reportlab.lib.units import mm
from reportlab.lib.enums import TA_CENTER
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
R = Path(__file__).resolve().parents[1]
OUT = R/'dist'; OUT.mkdir(exist_ok=True)
VERSION = 'v0.11.0-verbal.4'
chapters = [
('Start und Installation', 'new-track', [
 'Dieses Paket basiert auf Melodee 0.11.0 von Kerem Kiliç (Ellic Studio). Verbal stammt von Paul Weigl. Es ist für die MPC Sample mit Melodee gedacht, nicht für die Live III. Verbal 0.2.2 behebt den Absturz durch einen unzulässigen Audioeingangs-Zugriff im Synth-Adapter. Firmware 1.4 ist dafür nicht erforderlich; 1.3.0.12 bleibt unterstützt.',
 'Schalte das Gerät aus und sichere deine SD-Karte, besonders autorun und Projekte. Ersetze den gesicherten autorun- und Verbal-Instrument-Ordner durch das vollständige neue SD-Paket im Karten-Hauptverzeichnis. Melodee und die Verbal-.so müssen zusammen aktualisiert werden. Dort stehen autorun/, autorun.sh und Melodee/Plugins/Verbal Instrument/ mit der .so und ihrer .sample-pages.json. Bei SampleBoot bleibt dessen bisheriges Verfahren für Mod-Einträge maßgeblich.',
 'Developer Mode bleibt wie bei Melodee eingeschaltet. Kein SSH und keine Root-Befehle nötig. Manuelle SD-Installation: Dieses Paket gehört nicht in den automatischen Updater des ursprünglichen Melodee. Unterstützte Basis-Firmware: 1.3.0.12, 1.4.0.7, 1.4.0.8.',
 'Kopfhörer anschließen. Unter About muss '+VERSION+' erscheinen. Wähle eine leere Spur, drehe hinter Audio auf Voice2MIDI und drücke den Encoder. Verbal wird automatisch geladen; die Aufnahmeseite öffnet sich. Intern bleibt die Spur eine kompatible Plugin-Spur.'
], []),
('Bedienung und Seitenwechsel', None, [
 'B1, B2 und B3 sind die drei Tasten über dem Display, von links nach rechts. K1, K2 und K3 sind die drei Drehregler darunter. Der Hauptencoder ist das Rad rechts neben dem Display.',
 'Es gibt keine zusätzliche Choose-a-page-Bestätigung mehr. Auf der Synth-Seite sind die sichtbaren Parameter sofort über K1–K3 erreichbar. Melodees normale Abholfunktion bleibt erhalten: Falls ein Reglerwert zunächst wartet, bewege den physischen Regler durch den gespeicherten Wert.',
 'Die Tastatur zeigt acht Oktaven von C0 bis B7, insgesamt 96 Noten. Hervorgehoben werden tatsächliche Tonlagen und erzeugte Akkordtöne. Die Anzeige ist keine spielbare Touch-Tastatur. Noten außerhalb ihres Bereichs werden weiterhin verarbeitet.',
 'Die Bilder stammen aus dem Renderer der neuen Oberfläche mit Beispielwerten. Sie sind keine Fotos eines bereits getesteten Geräts.'
], [
 ('Aufnahmeseite','Encoder drehen / B2','Wechselt RECORD, PITCH, INPUT und MIXER. Ein Schritt nach links von RECORD führt direkt zum MIXER.'),
 ('Aufnahmeseite','B1 SYNTH','Öffnet die Synth-Einstellungen. Das Mikrofon bleibt auf Stage live, während du den Klang einstellst.'),
 ('Aufnahmeseite','B3 / Encoder drücken','Startet die Aufnahme oder beendet sie. Auch die physische STOP-Taste beendet den Take.'),
 ('Synth-Seite','Encoder / − und +','Wechselt die vier Synth-Seiten. K1–K3 verändern die sichtbaren Werte; B1 SYNTH blättert ebenfalls weiter.'),
 ('Synth-Seite','B2 VOICE MIDI','Zurück zur Aufnahme. SHIFT+B2 öffnet weiterhin Melodees ARP-Seite; B3 FX führt zu den normalen Spureffekten.'),
 ('Überall','Encoder halten','MENU öffnen, HERE wählen. VOICE MIDI steht auf Instrument-Stage, Edit und Roll an erster Stelle.')
]),
('STOP MENU: Schnell zu einer Seite', 'stop-menu', [
 'STOP wirkt sofort. Halte die Taste mindestens eine halbe Sekunde, um STOP MENU zu öffnen. Nach dem Loslassen bleibt das Menü offen. Seine Kacheln liegen wie die Hardware-Pads: 1–4 unten und 13–16 oben. Eine Menü-Auswahl spielt keine Note.',
 'Pad 10 öffnet VOICE MIDI für die ausgewählte Plugin-Instrumentenspur. Es wählt keine andere Spur und lädt keinen neuen Synth. Wähle vorher eine passende Instrumentenspur. Im Basic-Modus bleiben MOTION und LOOPER ausgeblendet.',
 'SHIFT+STOP bleibt Panic; SEQ+STOP behält seine bisherige Funktion. Bei laufender Gesangsaufnahme, Ladeprozessen oder Bestätigungsfragen hat die jeweilige Bedienung Vorrang. Eine weitere Taste, ein Pad oder ein Drehregler vor Ablauf der halben Sekunde unterbricht das lange Drücken. STOP+Pad ohne angezeigtes Menü ist kein neues Kürzel.'
], [
 ('Pad 1–16','Kachel öffnen','Öffnet die im Menü am entsprechenden Pad angezeigte Seite.'),
 ('Encoder / PUSH','Wählen / öffnen','Drehen markiert eine Kachel; Drücken öffnet sie. B3 OPEN öffnet ebenfalls die markierte Kachel.'),
 ('B1 BACK','Zurück','Schließt das Schnellmenü ohne Seitenwechsel.'),
 ('B2 HERE','Seitenfunktionen','Zeigt die kontextbezogenen Funktionen der bisherigen Seite, wie im normalen Melodee-Menü.')
]),
('RECORD: Aufnahme vorbereiten', 'record', [
 'Beginne zum Test in einem neuen Projekt: interner Takt, vier Takte, 1/16, ADD und Mono. Drücke B3 RECORD und singe zwei längere, deutlich getrennte Töne. Diese Version startet sofort, ohne Einzähler. Mit B3 STOP oder STOP beendest du vorzeitig; andernfalls endet der Take nach der eingestellten Taktzahl.'
], [
 ('K1 QUANTIZE','Off bis 1/64T','Rückt erkannte Notenanfänge und -enden nach der Analyse auf ein Zeitraster. Off behält die geschätzte Aufnahmezeit. Auswahl: Off, 1/8, 1/8T, 1/16, 1/16T, 1/32, 1/32T, 1/64, 1/64T. T bedeutet Triolen. Es ist kein Regler für Live-Latenz.'),
 ('K2 BARS','1–16 Takte','Aufnahmelänge ab Pattern-Anfang, insgesamt höchstens 120 Sekunden. STOP kann früher beenden. Der eingestellte Bereich bestimmt auch die Pattern-Länge und den REPLACE-Bereich.'),
 ('K3 WRITE','ADD / REPLACE','ADD ergänzt vorhandene Noten. REPLACE entfernt Noten, die im eingestellten Aufnahmebereich beginnen, und setzt den analysierten Take ein. Beides lässt sich als ein Bearbeitungsschritt rückgängig machen.')
]),
('PITCH: Tonart und Akkorde', 'pitch', [
 'Für einen unverfälschten Erkennungstest zunächst Chromatic und Mono wählen. Die Eingabe ist einstimmiger Gesang oder Summen. Mehrere gleichzeitig gesungene Stimmen werden nicht als einzelne Stimmen transkribiert.'
], [
 ('K1 ROOT','C–B','Grundton der ausgewählten Skala. ROOT transponiert nicht pauschal jede gesungene Note um diesen Abstand.'),
 ('K2 SCALE','Chromatic / Major / Minor','Chromatic erlaubt alle Halbtöne. Major und Minor korrigieren erkannte Tonhöhen auf nahe erlaubte Skalentöne.'),
 ('K3 CHORD','Mono und 6 Akkordarten','Mono schreibt eine Note. Major, Minor, Fifth, Octave, Maj7 und Min7 erzeugen feste Akkordintervalle aus dem erkannten Grundton. Das ist keine mehrstimmige Akkorderkennung. Feste Akkordintervalle können auch Töne außerhalb der gewählten Skala erzeugen.')
]),
('INPUT: Erkennung einstellen', 'input', [
 'Startwerte: INPUT GAIN 0 dB, GATE −48 dB, CLEANUP 60 ms. Die Pegelanzeige ist eine relative Orientierung, kein kalibriertes dBFS-Messgerät. Das Live-Synth-Monitoring ist vorläufig; die Bereinigung erfolgt nach STOP.'
], [
 ('K1 INPUT GAIN','−12 bis +24 dB','Software-Verstärkung für Erkennung und direkte Mikrofon-Abhöre. Höher hilft bei leisem Eingang, verstärkt aber auch Störungen. Bereits am Wandler übersteuertes Audio kann damit nicht repariert werden. Die bisherige Eingangsverstärkung bleibt zusätzlich wirksam.'),
 ('K2 GATE','−70 bis −20 dB','Mindestenergie für die Notenerkennung. Weiter negativ: leisere Töne werden akzeptiert, aber mehr Geräusche auch. Weniger negativ: strenger, kann leise Silben verschlucken. GATE schaltet die direkte Voice-Abhöre nicht stumm.'),
 ('K3 CLEANUP','20–150 ms','Mindestdauer stabiler Noten und Unterdrückung kurzer Fehlwechsel/Aussetzer in der Offline-Analyse. Höher glättet stärker, kann aber gewünschte kurze Noten entfernen. Bei schnellen Silben niedriger wählen. Echte leise Silbenpausen bleiben getrennt.')
]),
('MIXER: Eigene Stimme und Synth hören', 'mixer', [
 'Diese Seite regelt deine Live-Abhöre. Die Notenerkennung läuft unabhängig davon weiter. Der MIXER lässt sich auch während einer Aufnahme bedienen; die anderen Aufnahmeparameter sind für den laufenden Take fest.',
 'Die direkte Stimme wird trocken zum Kopfhörer-/Line-Ausgang gemischt, außerhalb von Detektor, Aufnahmebuffer und Mastereffekten. Sie wird nicht als Audiospur aufgenommen und nicht in USB-Stems eingefügt. Vermeide Lautsprecher, die wieder ins Mikrofon einstreuen.'
], [
 ('K1 SYNTH/VOICE','Synth bis Voice','Ganz links: nur Synth. Ganz rechts: nur Mikrofon. Dazwischen beide. Auch bei nur Voice werden weiterhin MIDI-Noten erkannt und gespeichert.'),
 ('K2 VOICE LEVEL','Off–100%','Unabhängige Lautstärke der direkten Stimme. Off schaltet nur diese Abhöre stumm, nicht die Erkennung.'),
 ('K3 SYNTH LEVEL','Off–100%','Synth-Anteil der Live-Abhöre, zusätzlich zu Crossfade und normalem Spurpegel. Off erlaubt eine Aufnahme ohne hörbaren Synth. Beide Level auf Off ergeben eine stille MIDI-Aufnahme.')
]),
('OSCILLATOR 1: Grundklang', 'osc1', [
 'B1 SYNTH öffnet die native Melodee-Synthansicht. Die Schrift, Farben, Reglerbögen und Wertkarten folgen Melodee. Ältere Hosts behalten die SDK-Kompatibilitätsansicht. Plugin-IDs und alle 31 Parameterpositionen bleiben erhalten.'
], [
 ('K1 SOUND','8 Klangformen','Sine, Saw, Square, Triangle, Bass, Lead, Organ und FM Bell wählen den Hauptoszillator. Sine ist weich; Saw und Square liefern mehr Obertöne für den TONE-Filter.'),
 ('K2 LEVEL','0–80%','Gespeicherter Instrument-Ausgangspegel, linear. Dieser Wert beeinflusst auch spätere MIDI-Wiedergabe. Er ist unabhängig vom vorläufigen Aufnahme-Mixer.'),
 ('K3 EXPRESS','0.25–4.00x','Verstärkung der MIDI-Anschlagstärke für die Synth-Amplitude. 1.00x ist neutral. Höher macht schwache Anschläge kräftiger und begrenzt starke auf volle Amplitude. Verändert weder Tonerkennung noch Tonhöhe.')
]),
('OSCILLATOR 2: Zweite Klangquelle', 'osc2', [
 'Der zweite Oszillator erweitert den Klang. Bei BLEND 0 ist er unhörbar; Änderungen an OSC2, OCT2 oder DETUNE werden erst mit geöffnetem BLEND hörbar.'
], [
 ('K1 OSC2','8 Klangformen','Wellenform des zweiten Oszillators, dieselben acht Möglichkeiten wie bei SOUND.'),
 ('K2 OCT2','−2 bis +2 Oktaven','Tonlage des zweiten Oszillators relativ zum ersten. −1 liefert eine tiefere Lage, +1 eine höhere.'),
 ('K3 BLEND','0–100%','Pegel des zweiten relativ zum ersten Oszillator. 0 schaltet ihn aus. 100 bedeutet gleich große Beiträge beider Oszillatoren, nicht ausschließlich OSC2. Die Summe wird normalisiert, damit sie nicht einfach doppelt so laut wird.')
]),
('TONE AND TUNE: Farbe und Bewegung', 'tone', [
 'Beispiel für einen breiteren Lead: SOUND Saw, OSC2 Square, OCT2 0, BLEND 35%, DETUNE 7 ct. TONE öffnet den Klang. Für einen Bass kann OSC2 eine Oktave tiefer stehen.'
], [
 ('K1 TONE','150–10.000 Hz','Tiefpass-Grenzfrequenz des Synths. Kleiner macht ihn dunkler; größer lässt mehr Obertöne durch. Dies ist kein High-/Low-Cut am Mikrofon.'),
 ('K2 DETUNE','−50 bis +50 ct','Feinstimmung von OSC2. 100 Cent sind ein Halbton. Kleine Abweichungen erzeugen Schwebung; bei BLEND 0 ist der Effekt unhörbar.'),
 ('K3 GLIDE','0–250 ms','Glättung der Synth-Tonhöhe. Höher gleitet langsamer. Verändert den hörbaren Klang, nicht die gespeicherten MIDI-Startpositionen.')
]),
('ENVELOPE: Anschlag und Ausklang', 'envelope', [
 'Für präzise rhythmische Tests ATTACK kurz und GLIDE niedrig halten. Lange Anstiegszeiten können verspätet klingen, obwohl die MIDI-Note im Grid bereits richtig sitzt.'
], [
 ('K1 ATTACK','1–100 ms','Wie schnell eine Synth-Stimme nach Note-on anschwillt. Länger ergibt einen weicheren Einstieg.'),
 ('K2 RELEASE','10–800 ms','Wie lange der Klang nach Note-off ausblendet. Verlängert nicht die im Grid gespeicherte Notenlänge.'),
 ('K3 EXPRESS','0.25–4.00x','Derselbe gespeicherte Anschlagstärke-Regler wie auf OSCILLATOR 1. Beide Ansichten bearbeiten denselben Parameter, keine zwei getrennten Modulationen.')
]),
('Nach STOP: Analyse und Grid', 'analysis', [
 'Der Ladebalken zeigt Analyse, Bereinigung und Quantisierung. Danach öffnet sich Roll/Grid automatisch. Dort kannst du Tonhöhen, Anfänge und Längen wie gewohnt bearbeiten. Es gibt keinen MIDI-Dateiimport und keinen zweiten Echtzeit-Aufnahmedurchlauf.',
 'SHIFT+− macht die gesamte Einfügung rückgängig; Redo stellt sie wieder her. Speichere das Projekt normal, damit Noten und Synth-Zustand erhalten bleiben.',
 'Nach der Einfügung schließt die Mikrofon-Session. Für die Grid-Wiedergabe wird der normale Spurpegel wiederhergestellt. Der Aufnahme-Mixer ist zum Abhören des Takes gedacht. Der endgültige Synth-Pegel wird mit Synth LEVEL und Melodees regulärem Spurmixer eingestellt. Aufnahme-/Monitorwerte bleiben in der laufenden App-Session und werden nicht pro Synth-Patch gespeichert.',
 'Bereinigung verbessert kurze Erkennungsfehler, garantiert aber keine perfekte Transkription. Länger falsch erkannte oder falsch gesungene Töne können stehen bleiben. Höre den Take nach der Umwandlung ab.'
], []),
('Vorhandene Instrumente und Menü', 'menu', [
 'Auf einer vorhandenen Plugin-Instrumentenspur: Hauptencoder halten, HERE wählen. VOICE MIDI steht jetzt ganz oben. Die ausgewählte Spur und ihr aktuelles Pattern sind das Ziel. Wähle das gewünschte Ziel, bevor du die Aufnahmeseite öffnest.',
 'Damit kann auch ein anderes kompatibles Melodee-Instrument die erkannten Noten spielen. Die native Voice2MIDI-Funktion liegt im angepassten Melodee-Host; das Plugin allein erweitert unverändertes Melodee nicht um Grid-Schreibzugriff.',
 'Verwende internen, festen Takt. Externe MIDI-Clock/MTC wird für die Aufnahme abgelehnt. Tempoänderungen brechen den Take ab. Änderungen am Projekt oder Ziel verwerfen ein veraltetes Ergebnis. Grenzen: höchstens 120 Sekunden und 2048 erzeugte Noten.',
 'Beim Verlassen von Stage/Voice2MIDI, Spurwechsel oder Abziehen der Kopfhörer endet die Live-Mikrofon-Session. Die vorherigen Eingangseinstellungen werden wiederhergestellt.'
], []),
('Fehler finden und erster Gerätetest', None, [
 'Dies ist ein experimenteller Hardware-Testbuild. Desktop- und ARM64-Tests ersetzen keinen Test von Mikrofonrouting, Latenz und Erkennungsqualität auf deiner MPC Sample. Behalte deine bisherige funktionierende SD-Installation als Rückweg.',
 'Erster Test: neues Projekt, zwei längere gesummte Töne, Chromatic/Mono, vier Takte und 1/16. Prüfe danach Tonhöhe und Timing im Grid, Undo/Redo sowie Speichern und erneutes Laden.'
], [
 ('Kein Pegel','Kopfhörer / Eingang','Kopfhörer zuerst anschließen. Das interne Mikrofon muss verfügbar sein. Rear-Input-Spuren oder Loops können den gemeinsamen ADC belegen. INPUT GAIN und vorhandene Eingangsverstärkung prüfen.'),
 ('Pegel, keine Noten','GATE / CLEANUP','Länger summen, Gate etwas weiter negativ setzen, Cleanup verringern. Chromatic/Mono verwenden. Ein leerer Take ändert vorhandene Noten nicht; die Seite bleibt erneut bedienbar.'),
 ('Noten, kein Synth','MIXER / LEVEL','Crossfade, SYNTH LEVEL, Synth LEVEL, Spur-Mute und Hauptlautstärke prüfen. Ganz rechts am Crossfade hörst du absichtlich nur deine Stimme.'),
 ('Zu viele kurze Noten','CLEANUP / Umgebung','Cleanup moderat erhöhen, näher ans Mikrofon gehen, Kopfhörer verwenden. Hohe Verstärkung hebt auch Umgebungsgeräusche an.'),
 ('Kurze Noten fehlen','CLEANUP / GATE','Cleanup niedriger wählen und Gate etwas öffnen. Ein strenger Gate-Wert kann leise Anfänge abschneiden.'),
 ('Regler reagiert spät','Abholfunktion','Den physischen K-Regler durch den angezeigten gespeicherten Wert drehen. Danach übernimmt er. Das ist Melodees normale Übernahme, kein eingefrorener Regler.')
])]

pdfmetrics.registerFont(TTFont('VerbalText',str(R/'build/deps/rubik/Rubik-VF.ttf')))
styles=getSampleStyleSheet()
for style in styles.byName.values(): style.fontName='VerbalText'
styles.add(ParagraphStyle(name='ManualBody',fontName='VerbalText',fontSize=10.2,leading=14,spaceAfter=7))
styles.add(ParagraphStyle(name='Cell',fontName='VerbalText',fontSize=9.2,leading=12))
styles.add(ParagraphStyle(name='CaptionSmall',fontName='VerbalText',fontSize=8.5,leading=11,textColor=colors.HexColor('#56616d'),alignment=TA_CENTER,spaceAfter=10))
def para(text,style='ManualBody'): return Paragraph(escape(text),styles[style])
flow=[Paragraph('VERBAL',styles['Title']),para('Mikrofon zu MIDI im Melodee-Grid'),para('Bebilderte Bedienungsanleitung · '+VERSION),para('Verbal Instrument 0.2.2 · MPC Sample'),Spacer(1,8*mm),para('Auf Basis von Melodee von Kerem Kiliç (Ellic Studio). Verbal von Paul Weigl.'),para('Die Oberfläche bleibt auf Englisch. Diese Anleitung erklärt alle Verbal-Felder auf Deutsch. Die Abbildungen zeigen den aktuellen Renderer mit Beispielwerten.'),Spacer(1,8*mm)]
html=['<!doctype html><html lang="de"><meta charset="utf-8"><title>Verbal – bebilderte Anleitung</title><style>body{font:16px/1.5 system-ui;max-width:980px;margin:40px auto;padding:0 24px;color:#19212b}h1,h2{color:#254b4d}section{margin:48px 0;page-break-before:always}img{width:min(100%,640px);display:block;margin:16px auto}table{border-collapse:collapse;width:100%}td,th{padding:10px;border:1px solid #ccd4da;text-align:left;vertical-align:top}th{background:#e8eef0}small{color:#596672}@media print{body{font-size:11pt}img{max-width:140mm}section{break-before:page}tr{break-inside:avoid}}</style><h1>Verbal – bebilderte Anleitung</h1><p>'+escape(VERSION)+' · Verbal Instrument 0.2.2 · MPC Sample</p><p>Melodee von Kerem Kiliç (Ellic Studio), Verbal von Paul Weigl.</p>']
for index,(title,img,paragraphs,rows) in enumerate(chapters,1):
 flow.append(PageBreak());flow.append(Paragraph(str(index)+'. '+escape(title),styles['Heading1']))
 html.append('<section><h2>'+str(index)+'. '+escape(title)+'</h2>')
 if img:
  path=R/'build/verbal-preview/menustop.png' if img=='stop-menu' else R/'docs/images/verbal'/f'{img}.png'
  assert path.is_file(),path
  if img=='stop-menu': (OUT/'Stop-Menu.png').write_bytes(path.read_bytes())
  flow.append(Image(str(path),width=140*mm,height=105*mm));flow.append(para('Beispielansicht der implementierten Oberfläche','CaptionSmall'))
  html.append('<img alt="'+escape(title)+'" src="data:image/png;base64,'+base64.b64encode(path.read_bytes()).decode()+'">')
 for text in paragraphs:flow.append(para(text));html.append('<p>'+escape(text)+'</p>')
 if rows:
  data=[[para(x,'Cell') for x in ('Feld / Taste','Bereich / Aktion','Bedeutung und Anwendung')]]+[[para(x,'Cell') for x in row] for row in rows]
  table=Table(data,colWidths=[34*mm,39*mm,101*mm],repeatRows=1,hAlign='LEFT')
  table.setStyle(TableStyle([('BACKGROUND',(0,0),(-1,0),colors.HexColor('#e8eef0')),('GRID',(0,0),(-1,-1),.4,colors.HexColor('#ccd4da')),('VALIGN',(0,0),(-1,-1),'TOP'),('LEFTPADDING',(0,0),(-1,-1),6),('RIGHTPADDING',(0,0),(-1,-1),6),('TOPPADDING',(0,0),(-1,-1),7),('BOTTOMPADDING',(0,0),(-1,-1),7)]));flow.append(table)
  html.append('<table><tr><th>Feld / Taste</th><th>Bereich / Aktion</th><th>Bedeutung und Anwendung</th></tr>')
  for row in rows:html.append('<tr>'+''.join('<td>'+escape(x)+'</td>' for x in row)+'</tr>')
  html.append('</table>')
 html.append('</section>')
def footer(canvas,doc):
 canvas.saveState();canvas.setFont('VerbalText',8);canvas.setFillColor(colors.HexColor('#596672'));canvas.drawString(18*mm,12*mm,'Verbal / Melodee · '+VERSION);canvas.drawRightString(192*mm,12*mm,str(doc.page));canvas.restoreState()
pdf=OUT/'Verbal-Guide-DE.pdf'
SimpleDocTemplate(str(pdf),pagesize=(210*mm,297*mm),leftMargin=18*mm,rightMargin=18*mm,topMargin=18*mm,bottomMargin=20*mm,title='Verbal – bebilderte Bedienungsanleitung',author='Paul Weigl').build(flow,onFirstPage=footer,onLaterPages=footer)
html.append('</html>');(OUT/'Verbal-Guide-DE.html').write_text('\n'.join(html),encoding='utf-8')
print(pdf)
