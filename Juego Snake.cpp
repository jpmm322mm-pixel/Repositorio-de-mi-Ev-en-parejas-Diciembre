#include <iostream>
#include <windows.h>
#include <conio.h>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
using namespace std;

const int ANCHO = 60;
const int ALTO  = 20;
const int MAX_JUGADORES = 50;

// -------- utilidades ----------

string intAString(int n) {
    stringstream ss;
    ss << n;
    return ss.str();
}

void gotoxy(int x, int y) {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos;
    dwPos.X = x;
    dwPos.Y = y;
    SetConsoleCursorPosition(hCon, dwPos);
}

void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 1;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

void setColor(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void dibujarJuego() {
    system("cls");
    for (int i = 0; i < ALTO + 2; i++) {
        for (int j = 0; j < ANCHO + 2; j++) {
            gotoxy(j, i);
            if (i == 0 || i == ALTO + 1 || j == 0 || j == ANCHO + 1) {
                cout << "#";
            }
        }
    }
}

// texto centrado “animado” para mensajes de nivel, win, lose
void mostrarAnimado(string texto, int tamInicial, int tamFinal,
                    int color1, int color2, int segundos) {
    int centroY = ALTO / 2;

    for (int tam = tamInicial; tam <= tamFinal; tam++) {
        int anchoTexto = texto.length() * tam;
        int centroX = (ANCHO / 2) - (anchoTexto / 2);

        setColor(color1);
        gotoxy(centroX, centroY);
        for (int i = 0; i < tam; i++) cout << texto;
        Sleep(500);

        setColor(color2);
        gotoxy(centroX, centroY);
        for (int i = 0; i < tam; i++) cout << texto;
        Sleep(500);
    }
    Sleep(segundos * 1000);
    setColor(7);
}

// -------- jugadores ganadores ----------

struct Jugador {
    string nombre;
    int longitud;
};

Jugador ganadores[MAX_JUGADORES];
int numGanadores = 0;

void cargarGanadores() {
    ifstream f("ganadores.txt");
    if (!f.is_open()) return;

    string nombre;
    while (f >> nombre && numGanadores < MAX_JUGADORES) {
        ganadores[numGanadores].nombre   = nombre;
        ganadores[numGanadores].longitud = nombre.length();
        numGanadores++;
    }
    f.close();
}

void guardarGanador(string nombre) {
    if (numGanadores < MAX_JUGADORES) {
        ganadores[numGanadores].nombre   = nombre;
        ganadores[numGanadores].longitud = nombre.length();
        numGanadores++;
    }
    ofstream f("ganadores.txt", ios::app);
    if (f.is_open()) {
        f << nombre << "\n";
        f.close();
    }
}

void ordenarAlfabetico() {
    for (int i = 0; i < numGanadores - 1; i++) {
        for (int j = 0; j < numGanadores - i - 1; j++) {
            if (ganadores[j].nombre > ganadores[j + 1].nombre) {
                Jugador aux      = ganadores[j];
                ganadores[j]     = ganadores[j + 1];
                ganadores[j + 1] = aux;
            }
        }
    }
}

void ordenarLongitud() {
    for (int i = 0; i < numGanadores - 1; i++) {
        for (int j = 0; j < numGanadores - i - 1; j++) {
            if (ganadores[j].longitud < ganadores[j + 1].longitud) {
                Jugador aux      = ganadores[j];
                ganadores[j]     = ganadores[j + 1];
                ganadores[j + 1] = aux;
            }
        }
    }
}

void mostrarGanadores() {
    system("cls");
    cout << "=== JUGADORES GANADORES ===\n\n";
    cout << "1. Orden Alfabetico\n";
    cout << "2. Orden Longitud (Mayor a Menor)\n";
    cout << "3. Volver\n";
    int op;
    cin >> op;

    if (op == 1) ordenarAlfabetico();
    else if (op == 2) ordenarLongitud();
    else return;

    cout << "\nLista:\n\n";
    for (int i = 0; i < numGanadores; i++) {
        cout << (i + 1) << ". " << ganadores[i].nombre
             << " (long: " << ganadores[i].longitud << ")\n";
    }
    system("pause");
}

// -------- clase Snake corregida ----------

class Snake {
private:
    int x[1000], y[1000];
    int largo;
    int dirX, dirY;
    int metaX, metaY;
    int nivel, metasNivel;
    int velocidad;
    int obstaculos[20][2];
    int numObstaculos;

public:
    Snake() {
        nivel = 1;
        resetearEstadoNivel();
    }

    void resetearEstadoNivel() {
        largo = 3;
        dirX = 1; dirY = 0;
        metasNivel = 0;
        velocidad = 150 - (nivel - 1) * 20;
        if (velocidad < 60) velocidad = 60;

        x[0] = ANCHO / 2;
        y[0] = ALTO / 2;
        for (int i = 1; i < largo; i++) {
            x[i] = x[0] - i;
            y[i] = y[0];
        }

        generarObstaculos();
        generarMeta();
        dibujarJuego();
    }

    void generarMeta() {
        do {
            metaX = (rand() % ANCHO) + 1;
            metaY = (rand() % ALTO) + 1;
        } while (esObstaculo(metaX, metaY));
    }

    bool esObstaculo(int mx, int my) {
        for (int i = 0; i < numObstaculos; i++) {
            if (obstaculos[i][0] == mx && obstaculos[i][1] == my) return true;
        }
        return false;
    }

    void generarObstaculos() {
        numObstaculos = nivel * 2;
        if (numObstaculos > 20) numObstaculos = 20;
        for (int i = 0; i < numObstaculos; i++) {
            obstaculos[i][0] = (rand() % (ANCHO - 2)) + 1;
            obstaculos[i][1] = (rand() % (ALTO - 2)) + 1;
        }
    }

    void dibujar() {
        // borrar solo la cola anterior
        gotoxy(x[largo - 1], y[largo - 1]);
        cout << " ";

        // mover cuerpo
        for (int i = largo - 1; i > 0; i--) {
            x[i] = x[i - 1];
            y[i] = y[i - 1];
        }

        // mover cabeza
        x[0] += dirX;
        y[0] += dirY;

        // dibujar cuerpo completo
        for (int i = 0; i < largo; i++) {
            if (x[i] > 0 && x[i] < ANCHO + 1 && y[i] > 0 && y[i] < ALTO + 1) {
                gotoxy(x[i], y[i]);
                if (i == 0) {
                    setColor(10);
                    cout << "O";
                } else {
                    setColor(2);
                    cout << "o";
                }
            }
        }

        // meta
        setColor(12);
        if (metaX > 0 && metaX < ANCHO + 1 && metaY > 0 && metaY < ALTO + 1) {
            gotoxy(metaX, metaY);
            cout << "*";
        }

        // obstaculos
        setColor(4);
        for (int i = 0; i < numObstaculos; i++) {
            if (obstaculos[i][0] > 0 && obstaculos[i][0] < ANCHO + 1 &&
                obstaculos[i][1] > 0 && obstaculos[i][1] < ALTO + 1) {
                gotoxy(obstaculos[i][0], obstaculos[i][1]);
                cout << "X";
            }
        }

        // info lateral
        setColor(7);
        gotoxy(ANCHO + 5, 5); cout << "Nivel: " << nivel << "   ";
        gotoxy(ANCHO + 5, 6); cout << "Metas: " << metasNivel << "/5   ";
        gotoxy(ANCHO + 5, 7); cout << "Largo: " << largo << "   ";
    }

    void cambiarDireccion(char t) {
        if ((t == 'w' || t == 'W') && dirY != 1)  { dirX = 0; dirY = -1; }
        if ((t == 's' || t == 'S') && dirY != -1) { dirX = 0; dirY = 1;  }
        if ((t == 'a' || t == 'A') && dirX != 1)  { dirX = -1; dirY = 0; }
        if ((t == 'd' || t == 'D') && dirX != -1) { dirX = 1;  dirY = 0; }
    }

    bool colision() {
        if (x[0] <= 0 || x[0] >= ANCHO + 1 || y[0] <= 0 || y[0] >= ALTO + 1)
            return true;

        for (int i = 1; i < largo; i++) {
            if (x[0] == x[i] && y[0] == y[i]) return true;
        }
        for (int i = 0; i < numObstaculos; i++) {
            if (x[0] == obstaculos[i][0] && y[0] == obstaculos[i][1]) return true;
        }
        return false;
    }

    bool verificarMeta() {
        return (x[0] == metaX && y[0] == metaY);
    }

    bool comer() {
        largo++;              // crece
        metasNivel++;
        generarMeta();

        if (metasNivel >= 5) {
            nivel++;
            metasNivel = 0;
            if (nivel > 5) {
                return true; // ganó todos los niveles
            }
            generarObstaculos();
            mostrarAnimado("Nivel " + intAString(nivel), 5, 5, 10, 15, 3);
            resetearEstadoNivel();
        }
        return false;
    }

    bool jugar(string nombre) {
        nivel = 1;
        resetearEstadoNivel();
        mostrarAnimado("Nivel " + intAString(nivel), 5, 5, 10, 15, 3);

        while (true) {
            dibujar();
            Sleep(velocidad);

            if (kbhit()) {
                cambiarDireccion(getch());
            }

            if (colision()) {
                mostrarAnimado("You Lose!", 5, 8, 12, 7, 2);
                return false;
            }

            if (verificarMeta()) {
                bool ganoTodo = comer();
                if (ganoTodo && nivel > 5) {
                    mostrarAnimado("You Win!", 5, 5, 10, 15, 3);
                    guardarGanador(nombre);
                    return true;
                }
            }
        }
    }
};

// -------- main ----------

int main() {
    srand(time(NULL));
    ocultarCursor();
    cargarGanadores();

    Snake juego;
    string nombre;
    int opcion;

    do {
        system("cls");
        cout << "=== JUEGO SNAKE (5 NIVELES) ===\n\n";
        cout << "1. Nuevo juego\n";
        cout << "2. Ver ganadores\n";
        cout << "3. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            cout << "Nombre del jugador (una palabra): ";
            cin >> nombre;
            bool gano = juego.jugar(nombre);
            if (gano) {
                cout << "Felicidades, ganaste!\n";
            } else {
                cout << "Game Over.\n";
            }
            system("pause");
        } else if (opcion == 2) {
            mostrarGanadores();
        }
    } while (opcion != 3);

    return 0;
}

