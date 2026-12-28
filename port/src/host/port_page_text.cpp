#include "port_page_text.hpp"

#include <iterator>

namespace fepor_page {
namespace {

using fepor_pc::Lang;
using fepor_pc::Words;

struct Entry {
  Word ID;
  Words TEXT;
};

const Entry TABLE[] = {
  {Word::Controls, {{"Controls", "Steuerung", "Commandes", "Controles", "Comandi"}}},
  {Word::Textures, {{"Textures", "Texturen", "Textures", "Texturas", "Texture"}}},
  {Word::Help, {{"Help", "Hilfe", "Aide", "Ayuda", "Aiuto"}}},
  {Word::Keyboard, {{"Keyboard", "Tastatur", "Clavier", "Teclado", "Tastiera"}}},
  {Word::Controller, {{"Controller", "Controller", "Manette", "Mando", "Controller"}}},
  {Word::Elsewhere,
    {{"All other settings: PC Settings, in Options, the map menu and the File Menu.",
      "Alles andere: PC-Optionen, in den Optionen, im Karten- und im Dateimenü.",
      "Tout le reste : Options PC, dans Options, le menu de carte et le menu Fichier.",
      "Lo demás: Opciones PC, en Opciones, el menú del mapa y el de archivos.",
      "Tutto il resto: Opzioni PC, in Opzioni, nel menu mappa e nel menu file."}}},
  {Word::LinkHelp,
    {{"Choose the keys and buttons, see the folders.", "Tasten und Knöpfe wählen, Ordner ansehen.",
      "Choisir touches et boutons, voir les dossiers.", "Elegir teclas y botones, ver las carpetas.",
      "Scegliere tasti e pulsanti, vedere le cartelle."}}},
  // the names of what a button does. the first eight are the game's own words
  {Word::Confirm, {{"Confirm", "Bestätigen", "Valider", "Aceptar", "Conferma"}}},
  {Word::Cancel, {{"Cancel", "Abbruch", "Annuler", "Cancelar", "Annulla"}}},
  {Word::NextUnit, {{"Next Unit", "Nächste Einheit", "Unité suivante", "Siguiente unidad", "Unità successiva"}}},
  {Word::Status, {{"Status", "Status", "Statut", "Información", "Stato"}}},
  {Word::MapMenu, {{"Map Menu", "Karten-Menü", "Menu de carte", "Menú mapa", "Menu mappa"}}},
  {Word::Conditions, {{"Conditions", "Lage", "Situation", "Estado", "Rapporto"}}},
  {Word::Zoom, {{"Zoom", "Zoom", "Zoom", "Zoom", "Zoom"}}},
  {Word::NextPage, {{"Next Page", "Nächste Seite", "Page suivante", "Página siguiente", "Pagina succ."}}},
  {Word::Cursor, {{"Cursor", "Cursor", "Curseur", "Cursor", "Cursore"}}},
  {Word::Camera, {{"Camera", "Kamera", "Caméra", "Cámara", "Visuale"}}},
  {Word::Dpad, {{"D-pad", "Steuerkreuz", "Croix", "Cruceta", "Croce"}}},
  {Word::Menu, {{"This Menu", "Dieses Menü", "Ce menu", "Este menú", "Questo menu"}}},
  {Word::WayUp, {{"Up", "hoch", "haut", "arriba", "su"}}},
  {Word::WayDown, {{"Down", "runter", "bas", "abajo", "giù"}}},
  {Word::WayLeft, {{"Left", "links", "gauche", "izquierda", "sinistra"}}},
  {Word::WayRight, {{"Right", "rechts", "droite", "derecha", "destra"}}},
  {Word::ConfirmHelp,
    {{"Choose a unit or a command.", "Eine Einheit oder einen Befehl wählen.", "Choisir une unité ou un ordre.",
      "Elegir una unidad o una orden.", "Scegliere un'unità o un ordine."}}},
  {Word::CancelHelp,
    {{"Go back one step.", "Einen Schritt zurück.", "Revenir en arrière.", "Volver atrás.", "Tornare indietro."}}},
  {Word::NextUnitHelp,
    {{"Jump to the next unit on the map.", "Zur nächsten Einheit auf der Karte.", "Aller à l'unité suivante sur la carte.",
      "Ir a la siguiente unidad del mapa.", "Passare all'unità successiva."}}},
  {Word::StatusHelp,
    {{"Show a unit's status, or help in menus.", "Status einer Einheit, in Menüs die Hilfe.",
      "Statut d'une unité, ou aide dans les menus.", "Ver una unidad, o la ayuda en los menús.",
      "Stato di un'unità, o aiuto nei menu."}}},
  {Word::MapMenuHelp,
    {{"Open the map menu.", "Das Karten-Menü öffnen.", "Ouvrir le menu de carte.", "Abrir el menú del mapa.",
      "Aprire il menu della mappa."}}},
  {Word::ConditionsHelp,
    {{"Show the conditions, or skip a scene.", "Die Lage zeigen, Szenen überspringen.",
      "Voir la situation, passer les scènes.", "Ver el estado, saltar escenas.", "Mostrare il rapporto, saltare le scene."}}},
  {Word::ZoomHelp,
    {{"Zoom on the map, or turn back a page.", "Karte zoomen oder zurückblättern.",
      "Zoom sur la carte, ou page précédente.", "Zoom del mapa, o página anterior.",
      "Zoom sulla mappa, o pagina precedente."}}},
  {Word::NextPageHelp,
    {{"Turn to the next page.", "Zur nächsten Seite blättern.", "Aller à la page suivante.",
      "Pasar a la página siguiente.", "Andare alla pagina successiva."}}},
  {Word::CursorHelp,
    {{"Move the cursor with the stick.", "Den Cursor mit dem Stick bewegen.", "Déplacer le curseur avec le stick.",
      "Mover el cursor con el stick.", "Spostare il cursore con lo stick."}}},
  {Word::CameraHelp,
    {{"Turn the camera on the map.", "Die Kamera auf der Karte drehen.", "Tourner la caméra sur la carte.",
      "Girar la cámara del mapa.", "Ruotare la visuale sulla mappa."}}},
  {Word::DpadHelp,
    {{"Move the cursor with the D-pad.", "Den Cursor mit dem Steuerkreuz bewegen.", "Déplacer le curseur avec la croix.",
      "Mover el cursor con la cruceta.", "Spostare il cursore con la croce."}}},
  {Word::MenuHelp,
    {{"Open and close this menu.", "Dieses Menü öffnen und schließen.", "Ouvrir et fermer ce menu.",
      "Abrir y cerrar este menú.", "Aprire e chiudere questo menu."}}},
  // which controller
  {Word::PortHelp,
    {{"Choose the controller to play with.", "Den Controller zum Spielen wählen.", "Choisir la manette à utiliser.",
      "Elegir el mando para jugar.", "Scegliere il controller da usare."}}},
  {Word::PortAuto, {{"Automatic", "Automatisch", "Automatique", "Automático", "Automatico"}}},
  {Word::PortNone, {{"Keyboard only", "Nur Tastatur", "Clavier seul", "Solo teclado", "Solo tastiera"}}},
  {Word::StickZone, {{"Stick Dead Zone", "Stick-Totzone", "Zone morte stick", "Zona muerta stick", "Zona morta stick"}}},
  {Word::CameraZone, {{"Camera Dead Zone", "Kamera-Totzone", "Zone morte caméra", "Zona muerta cámara", "Zona morta visuale"}}},
  {Word::Trigger, {{"Trigger Point", "Trigger-Punkt", "Point des gâchettes", "Punto de gatillos", "Punto dei grilletti"}}},
  {Word::StickZoneHelp,
    {{"How far the stick moves before it counts.", "Ab wann der Stick zählt.", "Course du stick avant qu'il réagisse.",
      "Cuánto se mueve el stick antes de contar.", "Quanto si muove lo stick prima di contare."}}},
  {Word::CameraZoneHelp,
    {{"How far the camera stick moves before it counts.", "Ab wann der Kamera-Stick zählt.",
      "Course du stick de caméra avant qu'il réagisse.", "Cuánto se mueve el stick de cámara antes.",
      "Quanto si muove lo stick della visuale."}}},
  {Word::TriggerHelp,
    {{"How far L and R are pulled before they count.", "Ab wann L und R als gedrückt zählen.",
      "Course de L et R avant qu'ils réagissent.", "Cuánto se aprietan L y R antes de contar.",
      "Quanto premere L e R prima di contare."}}},
  {Word::ResetKeys, {{"Reset Keyboard", "Standard-Tasten", "Touches d'origine", "Teclas originales", "Tasti originali"}}},
  {Word::ResetPad, {{"Reset Controller", "Standard-Knöpfe", "Boutons d'origine", "Botones originales", "Pulsanti originali"}}},
  {Word::ClearKeys, {{"Clear Keyboard", "Tasten entfernen", "Vider le clavier", "Quitar las teclas", "Togli i tasti"}}},
  {Word::ClearPad, {{"Clear Controller", "Knöpfe entfernen", "Vider la manette", "Quitar los botones", "Togli i pulsanti"}}},
  {Word::ResetKeysHelp,
    {{"Put every key back to where it started.", "Alle Tasten wieder wie am Anfang.",
      "Remettre toutes les touches d'origine.", "Volver a las teclas originales.", "Tornare ai tasti originali."}}},
  {Word::ResetPadHelp,
    {{"Put every button back to where it started.", "Alle Knöpfe wieder wie am Anfang.",
      "Remettre tous les boutons d'origine.", "Volver a los botones originales.", "Tornare ai pulsanti originali."}}},
  {Word::ClearKeysHelp,
    {{"Take every key off its action.", "Alle Tasten von den Aktionen lösen.", "Retirer toutes les touches des actions.",
      "Quitar todas las teclas de las acciones.", "Togliere tutti i tasti dalle azioni."}}},
  {Word::ClearPadHelp,
    {{"Take every button off its action.", "Alle Knöpfe von den Aktionen lösen.", "Retirer tous les boutons des actions.",
      "Quitar todos los botones de las acciones.", "Togliere tutti i pulsanti dalle azioni."}}},
  {Word::Again, {{"Press again", "Noch einmal", "Encore une fois", "Otra vez", "Ancora una volta"}}},
  {Word::Done, {{"Done", "Erledigt", "Terminé", "Hecho", "Fatto"}}},
  {Word::PressKey, {{"Press a key", "Taste drücken", "Une touche...", "Pulsa una tecla", "Premi un tasto"}}},
  {Word::PressButton, {{"Press a button", "Knopf drücken", "Un bouton...", "Pulsa un botón", "Premi pulsante"}}},
  {Word::WaitHelp,
    {{"Escape or a click stops waiting.", "Escape oder ein Klick bricht ab.", "Esc ou un clic pour arrêter.",
      "Escape o un clic para dejarlo.", "Esc o un clic per smettere."}}},
  {Word::Taken,
    {{"F1 is already in use.", "F1 ist schon belegt.", "F1 est déjà prise.", "F1 ya se usa.", "F1 è già usato."}}},
  {Word::Refused,
    {{"That can't be used there.", "Das geht dort nicht.", "Impossible ici.", "Eso no vale ahí.", "Lì non si può usare."}}},
  {Word::NoConfirm,
    {{"Confirm has no button. Go back again to leave.", "Bestätigen ist nicht belegt. Noch einmal zurück.",
      "Rien pour Valider. Encore une fois pour quitter.", "Nada para Aceptar. Otra vez para salir.",
      "Niente per Conferma. Di nuovo per uscire."}}},
  // the Textures page
  {Word::ReadAgain, {{"Read Folder Again", "Neu einlesen", "Relire le dossier", "Releer la carpeta", "Rileggi la cartella"}}},
  {Word::ReadAgainHelp,
    {{"Load pictures added since the game started.", "Neue Bilder seit dem Start laden.",
      "Charger les images ajoutées depuis.", "Cargar las imágenes añadidas.", "Caricare le immagini aggiunte."}}},
  {Word::PackFolder,
    {{"Pack folder, files found: ", "Paket-Ordner, Dateien: ", "Dossier du pack, fichiers : ",
      "Carpeta del pack, archivos: ", "Cartella del pacchetto, file: "}}},
  {Word::DumpFolder,
    {{"Dump folder:", "Export-Ordner:", "Dossier d'export :", "Carpeta de volcado:", "Cartella di esportazione:"}}},
  {Word::DumpLive,
    {{"Until the game closes, files so far: ", "Bis zum Beenden hier, Dateien: ", "Jusqu'à la fermeture, fichiers : ",
      "Hasta cerrar el juego, archivos: ", "Fino alla chiusura del gioco, file: "}}},
  {Word::NoFolder, {{"none", "keiner", "aucun", "ninguna", "nessuna"}}},
  // the Help page
  {Word::ResetOptions,
    {{"Reset All Options", "Alles auf Standard", "Options d'origine", "Opciones iniciales", "Opzioni iniziali"}}},
  {Word::ResetOptionsHelp,
    {{"Set every PC setting back to its default.", "Alle PC-Optionen auf Standard setzen.",
      "Remettre toutes les options PC par défaut.", "Volver a las opciones PC iniciales.",
      "Riportare le opzioni PC ai valori iniziali."}}},
  {Word::Version, {{"Version", "Version", "Version", "Versión", "Versione"}}},
  {Word::UserFolder,
    {{"Options, keys and saves:", "Optionen, Tasten und Spielstände:", "Options, touches et sauvegardes :",
      "Opciones, teclas y partidas:", "Opzioni, tasti e salvataggi:"}}},
  {Word::GuideFile,
    {{"Every option explained:", "Alle Optionen erklärt:", "Toutes les options expliquées :",
      "Todas las opciones explicadas:", "Tutte le opzioni spiegate:"}}},
  // the line of buttons
  {Word::Select, {{"Select", "Auswahl", "Choisir", "Elegir", "Scegli"}}},
  {Word::Change, {{"Change", "Ändern", "Changer", "Cambiar", "Cambia"}}},
  {Word::Clear, {{"Clear", "Löschen", "Effacer", "Borrar", "Togli"}}},
  {Word::Back, {{"Back", "Zurück", "Retour", "Atrás", "Indietro"}}},
  {Word::Page, {{"Page", "Seite", "Page", "Página", "Pagina"}}},
  // keys and buttons
  {Word::Up, {{"Up", "Hoch", "Haut", "Arriba", "Su"}}},
  {Word::Down, {{"Down", "Runter", "Bas", "Abajo", "Giù"}}},
  {Word::Left, {{"Left", "Links", "Gauche", "Izquierda", "Sinistra"}}},
  {Word::Right, {{"Right", "Rechts", "Droite", "Derecha", "Destra"}}},
  {Word::KeyEnter, {{"Enter", "Enter", "Entrée", "Intro", "Invio"}}},
  {Word::KeySpace, {{"Space", "Leertaste", "Espace", "Espacio", "Spazio"}}},
  {Word::KeyDelete, {{"Del", "Entf", "Suppr", "Supr", "Canc"}}},
  {Word::KeyEscape, {{"Esc", "Esc", "Esc", "Esc", "Esc"}}},
  {Word::StickLeft, {{"Left stick", "Stick links", "Stick gauche", "Stick izq.", "Stick sin."}}},
  {Word::StickRight, {{"Right stick", "Stick rechts", "Stick droit", "Stick der.", "Stick des."}}},
};
static_assert(std::size(TABLE) == static_cast<size_t>(Word::Count));

struct Slot {
  const char *KEY;
  Word NAME;
  // the direction behind the name, or Count
  Word WAY;
  Word HELP;
};

const Slot SLOTS[] = {
  {"a", Word::Confirm, Word::Count, Word::ConfirmHelp},
  {"b", Word::Cancel, Word::Count, Word::CancelHelp},
  {"x", Word::NextUnit, Word::Count, Word::NextUnitHelp},
  {"y", Word::Status, Word::Count, Word::StatusHelp},
  {"z", Word::MapMenu, Word::Count, Word::MapMenuHelp},
  {"start", Word::Conditions, Word::Count, Word::ConditionsHelp},
  {"l", Word::Zoom, Word::Count, Word::ZoomHelp},
  {"r", Word::NextPage, Word::Count, Word::NextPageHelp},
  {"dpad_up", Word::Dpad, Word::WayUp, Word::DpadHelp},
  {"dpad_down", Word::Dpad, Word::WayDown, Word::DpadHelp},
  {"dpad_left", Word::Dpad, Word::WayLeft, Word::DpadHelp},
  {"dpad_right", Word::Dpad, Word::WayRight, Word::DpadHelp},
  {"stick_up", Word::Cursor, Word::WayUp, Word::CursorHelp},
  {"stick_down", Word::Cursor, Word::WayDown, Word::CursorHelp},
  {"stick_left", Word::Cursor, Word::WayLeft, Word::CursorHelp},
  {"stick_right", Word::Cursor, Word::WayRight, Word::CursorHelp},
  {"cstick_up", Word::Camera, Word::WayUp, Word::CameraHelp},
  {"cstick_down", Word::Camera, Word::WayDown, Word::CameraHelp},
  {"cstick_left", Word::Camera, Word::WayLeft, Word::CameraHelp},
  {"cstick_right", Word::Camera, Word::WayRight, Word::CameraHelp},
  {"menu", Word::Menu, Word::Count, Word::MenuHelp},
};

const Slot *find(const std::string &KEY) {
  for (const Slot &S : SLOTS) {
    if (KEY == S.KEY) return &S;
  }
  return nullptr;
}

} // namespace

std::string word(Word WORD, Lang LANG) {
  for (const Entry &E : TABLE) {
    if (E.ID == WORD) return fepor_pc::encode(E.TEXT.IN[static_cast<int>(LANG)]);
  }
  return std::string();
}

std::string version() {
#ifdef FEPOR_VERSION
  return FEPOR_VERSION;
#else
  return "development build";
#endif
}

std::string slot_name(const std::string &KEY, Lang LANG) {
  const Slot *S = find(KEY);
  if (!S) return KEY;
  return S->WAY == Word::Count ? word(S->NAME, LANG) : word(S->NAME, LANG) + " " + word(S->WAY, LANG);
}

std::string slot_help(const std::string &KEY, Lang LANG) {
  const Slot *S = find(KEY);
  return S ? word(S->HELP, LANG) : std::string();
}

} // namespace fepor_page
