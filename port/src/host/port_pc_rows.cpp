#include "port_pc_rows.hpp"

#include <algorithm>

namespace fepor_pc {
namespace {

using namespace fepor_options;

// english, german, french, spanish and italian. KEY is the game's own word for the thing, the name is then that word
// with (PC) after it in the other four languages
const Row TABLE[] = {
  {FEPOR_OPT_WINDOW_FULLSCREEN,
    {{"Fullscreen", "Vollbild", "Plein écran", "Pantalla completa", "Schermo intero"}},
    nullptr,
    {{"Fill the whole screen.", "Den ganzen Bildschirm ausfüllen.", "Remplir tout l'écran.",
      "Llenar toda la pantalla.", "Riempire tutto lo schermo."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_WINDOW_SIZE,
    {{"Window Size", "Fenstergröße", "Taille de fenêtre", "Tamaño de ventana", "Misura finestra"}},
    nullptr,
    {{"Choose the size of the window.", "Die Größe des Fensters wählen.", "Choisir la taille de la fenêtre.",
      "Elegir el tamaño de la ventana.", "Scegliere la misura della finestra."}},
    Show::Cycle, FEPOR_OPT_WINDOW_FULLSCREEN, 0},
  {FEPOR_OPT_WINDOW_VSYNC,
    {{"V-Sync", "V-Sync", "V-Sync", "V-Sync", "V-Sync"}},
    nullptr,
    {{"Wait for the display between frames.", "Zwischen Bildern auf den Monitor warten.",
      "Attendre l'écran entre deux images.", "Esperar a la pantalla en cada imagen.",
      "Attendere lo schermo a ogni immagine."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_WINDOW_PAUSE_ON_FOCUS_LOST,
    {{"Background Pause", "Pause im Hintergrund", "Pause en retrait", "Pausa de fondo", "Pausa in sfondo"}},
    nullptr,
    {{"Pause when another window is in use.", "Anhalten, wenn ein anderes Fenster aktiv ist.",
      "Pause quand une autre fenêtre est active.", "Parar al usar otra ventana.",
      "Pausa quando si usa un'altra finestra."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_UI_FPS_OVERLAY,
    {{"Frame Rate", "Bildrate", "Images par seconde", "Fotogramas", "Fotogrammi"}},
    nullptr,
    {{"Show the frame rate in the corner.", "Die Bildrate in der Ecke anzeigen.",
      "Afficher la fréquence d'image dans un coin.", "Mostrar los fotogramas en una esquina.",
      "Mostrare i fotogrammi in un angolo."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GRAPHICS_WIDESCREEN,
    {{"Widescreen", "Breitbild", "Écran large", "Panorámico", "Schermo largo"}},
    nullptr,
    {{"Show the game in the shape of your window.", "Das Spiel im Format des Fensters zeigen.",
      "Adapter le jeu à la forme de la fenêtre.", "Adaptar el juego a la forma de la ventana.",
      "Adattare il gioco alla forma della finestra."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GRAPHICS_WIDESCREEN_HUD,
    {{"Widescreen HUD", "Breitbild-Anzeigen", "Infos écran large", "Paneles en ancho", "Riquadri in largo"}},
    nullptr,
    {{"Choose where panels sit in widescreen.", "Wo die Anzeigen im Breitbild stehen.",
      "Choisir la place des infos en écran large.", "Elegir dónde van los paneles.",
      "Scegliere dove stanno i riquadri."}},
    Show::Inline, FEPOR_OPT_GRAPHICS_WIDESCREEN, 1},
  {FEPOR_OPT_GRAPHICS_WIDESCREEN_BACKGROUNDS,
    {{"Wide Backgrounds", "Breite Hintergründe", "Fonds élargis", "Fondos anchos", "Sfondi in largo"}},
    nullptr,
    {{"Zoom pictures to fill a wide screen. Off keeps them 4:3.", "Bilder auf volle Breite zoomen, sonst 4:3.",
      "Agrandir les images, sinon rester en 4:3.", "Ampliar las imágenes, o dejarlas en 4:3.",
      "Ingrandire le immagini o lasciarle in 4:3."}},
    Show::Inline, FEPOR_OPT_GRAPHICS_WIDESCREEN, 1},
  {FEPOR_OPT_GRAPHICS_LOCK_ASPECT,
    {{"Lock Shape", "Format halten", "Format fixe", "Fijar formato", "Blocca formato"}},
    nullptr,
    {{"Keep the original picture shape.", "Das ursprüngliche Bildformat beibehalten.",
      "Conserver la forme d'image d'origine.", "Conservar la forma original de la imagen.",
      "Mantenere la forma originale."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GRAPHICS_RESOLUTION,
    {{"Resolution", "Auflösung", "Résolution", "Resolución", "Risoluzione"}},
    nullptr,
    {{"Choose how finely the game is drawn.", "Wie fein das Spiel gezeichnet wird.", "Choisir la finesse de l'image.",
      "Elegir la nitidez de la imagen.", "Scegliere la nitidezza del gioco."}},
    Show::Cycle, -1, 0},
  {FEPOR_OPT_GRAPHICS_RESAMPLER,
    {{"Scaling", "Skalierung", "Mise à l'échelle", "Escalado", "Adattamento"}},
    nullptr,
    {{"Smooth blends pixels. Sharp keeps scaled edges crisp.", "Weich glättet Pixel. Scharf hält Kanten klar.",
      "Lisse fond les pixels. Net garde des bords précis.", "Suave mezcla píxeles. Nítido mantiene bordes claros.",
      "Morbido sfuma i pixel. Nitido tiene i bordi netti."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GRAPHICS_MSAA,
    {{"Anti-aliasing", "Kantenglättung", "Anticrénelage", "Suavizado", "Antialiasing"}},
    nullptr,
    {{"Smooth the edges of 3D scenes.", "Die Kanten in 3D-Szenen glätten.", "Lisser les bords des scènes 3D.",
      "Suavizar los bordes de las escenas 3D.", "Smussare i bordi delle scene 3D."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GRAPHICS_FRAME_INTERPOLATION,
    {{"Smooth Camera", "Weiche Kamera", "Caméra fluide", "Cámara fluida", "Visuale fluida"}},
    nullptr,
    {{"Add frames when the camera moves.", "Zusätzliche Bilder bei Kamerafahrten.",
      "Ajouter des images quand la caméra bouge.", "Añadir imágenes al moverse la cámara.",
      "Aggiungere immagini quando si muove."}},
    Show::Cycle, -1, 0},
  {FEPOR_OPT_GRAPHICS_TEXTURE_PACK,
    {{"Texture Pack", "Texturpaket", "Pack de textures", "Pack de texturas", "Pacchetto texture"}},
    nullptr,
    {{"Use pictures from the textures folder.", "Bilder aus dem Ordner textures nutzen.",
      "Utiliser les images du dossier textures.", "Usar las imágenes de la carpeta textures.",
      "Usare le immagini della cartella textures."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GRAPHICS_TEXTURE_DUMP,
    {{"Texture Dump", "Textur-Export", "Export textures", "Volcar texturas", "Esporta texture"}},
    nullptr,
    {{"Save the game's textures as files.", "Die Texturen des Spiels als Dateien sichern.",
      "Enregistrer les textures du jeu en fichiers.", "Guardar las texturas como archivos.",
      "Salvare le texture del gioco in file."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GAME_LANGUAGE,
    {{"Language", "Sprache", "Langue", "Idioma", "Lingua"}},
    nullptr,
    {{"Choose the language of the game.", "Die Sprache des Spiels wählen.", "Choisir la langue du jeu.",
      "Elegir el idioma del juego.", "Scegliere la lingua del gioco."}},
    Show::Cycle, -1, 0},
  {FEPOR_OPT_GAME_SKIP_INTRO,
    {{"Skip Intro", "Intro überspringen", "Passer l'intro", "Saltar intro", "Salta intro"}},
    nullptr,
    {{"Skip the logos and opening movie.", "Logos und Vorspann überspringen.", "Passer les logos et l'introduction.",
      "Saltar los logos y la introducción.", "Saltare i loghi e il filmato iniziale."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GAME_INSTANT_TEXT,
    {{"Instant Text", "Sofortiger Text", "Texte instantané", "Texto al instante", "Testo istantaneo"}},
    nullptr,
    {{"Show each line of dialogue at once.", "Jede Dialogzeile sofort ganz zeigen.",
      "Afficher chaque réplique d'un seul coup.", "Mostrar cada frase de golpe.",
      "Mostrare subito ogni riga di dialogo."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GAME_FAST_TRANSITIONS,
    {{"Fast Transitions", "Kurze Übergänge", "Fondus rapides", "Fundidos rápidos", "Dissolvenze brevi"}},
    nullptr,
    {{"Shorten fades, scene moves and battle waits.", "Blenden, Szenenwege, Kampfpausen kürzen.",
      "Abréger fondus, scènes et pauses de combat.", "Acortar fundidos, escenas y pausas de combate.",
      "Ridurre dissolvenze, scene e pause in battaglia."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GAME_BATTLE_SPEED,
    {{"Battle Speed", "Kampf-Tempo", "Vitesse combat", "Ritmo de combate", "Velocità scontri"}},
    nullptr,
    {{"Speed up the battle scenes.", "Die Kampfszenen beschleunigen.", "Accélérer les scènes de combat.",
      "Acelerar las escenas de combate.", "Accelerare le scene di battaglia."}},
    Show::Cycle, -1, 0},
  {FEPOR_OPT_GAME_HOLD_A_SPEED,
    {{"Hold A: 2x Speed", "A halten: 2x Tempo", "Tenir A : vitesse 2x", "Mantener A: ritmo 2x", "Tenere A: velocità 2x"}},
    nullptr,
    {{"Hold A to speed up battles and map moves.", "Kämpfe und Züge doppelt so schnell.",
      "Combats et déplacements deux fois plus vite.", "Combates y movimientos al doble.",
      "Battaglie e spostamenti a velocità doppia."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_GAME_MAP_SPEED,
    {{"Map Speed", "Karten-Tempo", "Vitesse carte", "Ritmo del mapa", "Velocità mappa"}},
    nullptr,
    {{"Speed up moves and battles on the map.", "Züge und Kämpfe auf der Karte beschleunigen.",
      "Accélérer les actions sur la carte.", "Acelerar las acciones en el mapa.", "Accelerare le azioni sulla mappa."}},
    Show::Cycle, -1, 0},
  {FEPOR_OPT_GAME_SKIP_ENEMY_PHASE,
    {{"Skip with Start", "Mit Start auslassen", "Passer avec Start", "Saltar con Start", "Salta con Start"}},
    nullptr,
    {{"Skip a battle or the enemy's turn.", "Einen Kampf oder den Gegnerzug auslassen.",
      "Passer un combat ou le tour ennemi.", "Saltar un combate o el turno enemigo.", "Saltare uno scontro o il turno nemico."}},
    Show::Inline, -1, 0},
  {FEPOR_OPT_AUDIO_MASTER_VOLUME,
    {{"Master Volume", "Gesamtlautstärke", "Volume général", "Volumen general", "Volume generale"}},
    nullptr,
    {{"Adjust the volume of everything.", "Die Lautstärke von allem einstellen.", "Régler le volume de tout.",
      "Ajustar el volumen de todo.", "Regolare il volume di tutto."}},
    Show::Slider, -1, 0},
  {FEPOR_OPT_AUDIO_MUSIC_VOLUME,
    {{"PC Music Volume"}},
    "MCFG_BGM",
    {{"Adjust music on top of the game's setting.", "Musik, zusätzlich zur Einstellung im Spiel.",
      "Musique, en plus du réglage du jeu.", "Música, además del ajuste del juego.",
      "Musica, oltre all'opzione del gioco."}},
    Show::Slider, -1, 0},
  {FEPOR_OPT_AUDIO_SFX_VOLUME,
    {{"PC Effects Volume"}},
    "MCFG_SE",
    {{"Adjust effects on top of the game's setting.", "Effekte, zusätzlich zur Einstellung im Spiel.",
      "Effets, en plus du réglage du jeu.", "Efectos, además del ajuste del juego.",
      "Effetti, oltre all'opzione del gioco."}},
    Show::Slider, -1, 0},
  {FEPOR_OPT_UI_BUTTON_ICONS,
    {{"Button Icons", "Tastensymbole", "Icônes de touches", "Iconos de botones", "Icone dei tasti"}},
    nullptr,
    {{"Show the buttons of your own controller.", "Die Tasten des eigenen Controllers zeigen.",
      "Afficher les touches de votre manette.", "Mostrar los botones de tu mando.",
      "Mostrare i tasti del tuo controller."}},
    Show::Cycle, -1, 0},
};
static_assert(sizeof(TABLE) / sizeof(TABLE[0]) == ROWS);

bool is_switch(int INDEX) { return def(TABLE[INDEX].ID).TYPE == Type::Bool; }

} // namespace

const Row &row(int INDEX) { return TABLE[INDEX]; }

bool enabled(int INDEX) {
  const Row &ROW = TABLE[INDEX];
  if (layer(ROW.ID) == Layer::Override) return false;
  return ROW.PARENT < 0 || value(ROW.PARENT).I == ROW.PARENT_ON;
}

bool restart(int INDEX) { return def(TABLE[INDEX].ID).RESTART; }

int count(int INDEX) {
  const Def &DEF = def(TABLE[INDEX].ID);
  if (DEF.TYPE == Type::Bool) return 2;
  return DEF.TYPE == Type::Choice ? choice_count(DEF) : static_cast<int>(DEF.MAX - DEF.MIN) + 1;
}

std::string choice(int INDEX, int CHOICE) {
  if (is_switch(INDEX)) return CHOICE == 0 ? "On" : "Off";
  const Def &DEF = def(TABLE[INDEX].ID);
  return choice_label(DEF, DEF.TYPE == Type::Choice ? listed_choice(DEF, CHOICE) : CHOICE);
}

int active(int INDEX) {
  const int NOW = value(TABLE[INDEX].ID).I;
  if (is_switch(INDEX)) return NOW ? 0 : 1;
  const Def &DEF = def(TABLE[INDEX].ID);
  return DEF.TYPE == Type::Choice ? listed_place(DEF, NOW) : NOW - static_cast<int>(DEF.MIN);
}

bool step(int INDEX, int DIRECTION) {
  if (!enabled(INDEX)) return false;
  const int OLD = active(INDEX);
  const int NEW = std::clamp(OLD + DIRECTION, 0, count(INDEX) - 1);
  if (NEW == OLD) return false;
  const Def &DEF = def(TABLE[INDEX].ID);
  Value NEXT;
  if (is_switch(INDEX)) {
    NEXT.I = NEW == 0 ? 1 : 0;
  } else {
    NEXT.I = DEF.TYPE == Type::Choice ? listed_choice(DEF, NEW) : NEW + static_cast<int>(DEF.MIN);
  }
  return stage(TABLE[INDEX].ID, NEXT);
}

} // namespace fepor_pc
