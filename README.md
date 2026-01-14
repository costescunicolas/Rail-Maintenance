# Rail Maintenance - Simulator de Întreținere Feroviară

Acest proiect reprezintă o aplicație grafică 3D dezvoltată în C++ utilizând framework-ul de laborator (bazat pe OpenGL). Jucătorul controlează o drezină (handcar) cu scopul de a repara șinele care se defectează aleatoriu, asigurându-se că trenurile aflate în mișcare nu rămân blocate.

## 🕹️ Funcționalități principale

* **Lumea de Joc Dinamică**: Generarea unei hărți de 25x20 unități cu diverse tipuri de relief: câmpie, râu și munte.
* **Sistem de Trenuri**: Două tipuri de trenuri ("Normal" și "Express") care circulă între stații alese aleatoriu.
* **Mecanica de Defectare**: Șinele se pot defecta la intervale de timp, proces gestionat de clasa `GameWorld`.
* **Controlul Drezinei**: Jucătorul navighează pe rețeaua feroviară pentru a ajunge la secțiunile defecte și a le repara.
* **Minimap**: O vedere de sus (top-down) integrată în `Tema2` pentru a monitoriza starea rețelei și poziția trenurilor.
* **Interfață Utilizator (UI)**: Afișarea timpului de joc, a scorului și a numărului de șine defecte folosind un sistem de randare text.

## ⌨️ Controale

| Tastă | Acțiune |
| :--- | :--- |
| **W, A, S, D** | Deplasarea drezinei pe rețeaua de șine. |
| **F** | Repararea unei șine defecte (când jucătorul se află în proximitate). |
| **Click Dreapta + Mouse** | Controlul camerei în mod First Person sau Third Person (cu CTRL). |
| **Q, E** | Translația camerei pe axa verticală. |
| **O / P** | Comutare între proiecție Ortografică și Perspectivă. |

## 🏗️ Structura Proiectului

* **GameWorld**: Responsabilă pentru datele hărții, generarea traseului feroviar și logica de "break" a șinelor.
* **Train**: Implementează mișcarea vagoanelor pe baza progresului lungul șinei și logica de așteptare în stații.
* **Handcar**: Gestionează poziția jucătorului pe șine, rotația și logica de reparație a infrastructurii.
* **Tema2**: Clasa principală care coordonează randarea scenelor, gestionarea input-ului și logica de update a fiecărui cadru.
* **Mesh3D**: Modul utilitar pentru generarea geometriilor precum cuburi, cilindri, piramide și paralelograme.

## ⚖️ Condiții de Game Over

Jocul se termină dacă:
1. Trenul de tip "Normal" este blocat de o șină defectă pentru o durată ce depășește 30 de secunde.
2. Trenul de tip "Express" întâlnește o șină defectă direct în fața sa.

Scorul final este determinat de numărul de șine reparate de către jucător.

---

**Instrucțiuni de rulare:**
1. Proiectul necesită un mediu capabil să ruleze OpenGL și dependințele framework-ului de laborator (ex. GLFW, GLM).
2. Asigurați-vă că resursele (fonturile din folderul `assets`) sunt accesibile la runtime pentru randarea UI-ului.
