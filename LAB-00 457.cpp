#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

// ============================================================
//  CLASE: Jugador
// ============================================================
class Jugador
{
private:
    string nombre;
    int puntuacion;
    int victorias;
    int derrotas;
    int empates;

public:
    Jugador(string _nombre = "Jugador")
        : nombre(_nombre), puntuacion(0), victorias(0), derrotas(0), empates(0) {}

    int elegirJugada()
    {
        int opcion;
        cout << "\nELIGE TU JUGADA:" << endl;
        cout << "1. Piedra" << endl;
        cout << "2. Papel" << endl;
        cout << "3. Tijera" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        while (opcion < 1 || opcion > 3)
        {
            cout << "Opcion invalida. Elige 1, 2 o 3: ";
            cin >> opcion;
        }

        return opcion;
    }

    int elegirAleatorio()
    {
        return rand() % 3 + 1;
    }

    string getNombreJugada(int jugada)
    {
        switch (jugada)
        {
        case 1:
            return "Piedra";
        case 2:
            return "Papel";
        case 3:
            return "Tijera";
        default:
            return "Desconocida";
        }
    }

    void actualizarEstadisticas(int resultado)
    {
        if (resultado == 1)
        {
            victorias++;
            puntuacion += 3;
        }
        else if (resultado == -1)
        {
            derrotas++;
        }
        else
        {
            empates++;
            puntuacion += 1;
        }
    }

    void mostrarEstadisticas()
    {
        cout << "\nESTADISTICAS DE " << nombre << ":" << endl;
        cout << "   Victorias: " << victorias << endl;
        cout << "   Derrotas: " << derrotas << endl;
        cout << "   Empates: " << empates << endl;
        cout << "   Puntuacion: " << puntuacion << endl;
    }

    string getNombre() const { return nombre; }
    int getPuntuacion() const { return puntuacion; }
};

// ============================================================
//  CLASE: Juego
// ============================================================
class JuegoPPT
{
private:
    Jugador jugador;
    Jugador computadora;
    int rondasJugadas;
    int rondasMaximas;

public:
    JuegoPPT(int _rondasMaximas = 5)
        : jugador("Jugador"), computadora("Computadora"), rondasJugadas(0), rondasMaximas(_rondasMaximas)
    {
        srand(time(nullptr));
    }

    void iniciar()
    {
        cout << "========================================" << endl;
        cout << "PIEDRA, PAPEL O TIJERA" << endl;
        cout << "========================================" << endl;
        cout << "Mejor de " << rondasMaximas << " rondas." << endl;

        while (rondasJugadas < rondasMaximas)
        {
            cout << "\n--- RONDA " << (rondasJugadas + 1) << " de " << rondasMaximas << " ---" << endl;

            int jugadaJugador = jugador.elegirJugada();
            int jugadaComputadora = computadora.elegirAleatorio();

            cout << "\nJugador elige: " << jugador.getNombreJugada(jugadaJugador) << endl;
            cout << "Computadora elige: " << computadora.getNombreJugada(jugadaComputadora) << endl;

            int resultado = determinarGanador(jugadaJugador, jugadaComputadora);

            if (resultado == 1)
            {
                cout << "\nJugador GANA LA RONDA!" << endl;
            }
            else if (resultado == -1)
            {
                cout << "\nComputadora GANA LA RONDA!" << endl;
            }
            else
            {
                cout << "\nEMPATE!" << endl;
            }

            jugador.actualizarEstadisticas(resultado);
            computadora.actualizarEstadisticas(-resultado);

            rondasJugadas++;
        }

        mostrarGanadorFinal();
        jugador.mostrarEstadisticas();
    }

    int determinarGanador(int jugada1, int jugada2)
    {
        if (jugada1 == jugada2)
            return 0;

        if ((jugada1 == 1 && jugada2 == 3) ||
            (jugada1 == 3 && jugada2 == 2) ||
            (jugada1 == 2 && jugada2 == 1))
        {
            return 1;
        }

        return -1;
    }

    void mostrarGanadorFinal()
    {
        cout << "\n========================================" << endl;
        cout << "RESULTADO FINAL" << endl;
        cout << "========================================" << endl;

        int puntosJugador = jugador.getPuntuacion();
        int puntosComputadora = computadora.getPuntuacion();

        if (puntosJugador > puntosComputadora)
        {
            cout << "Jugador GANA EL JUEGO!" << endl;
        }
        else if (puntosJugador < puntosComputadora)
        {
            cout << "Computadora GANA EL JUEGO!" << endl;
        }
        else
        {
            cout << "EMPATE FINAL!" << endl;
        }
    }

    bool jugarDeNuevo()
    {
        cout << "\nQuieres jugar de nuevo? (1=Si / 2=No): ";
        int opcion;
        cin >> opcion;
        return opcion == 1;
    }
};

// ============================================================
//  FUNCION PRINCIPAL
// ============================================================
int main()
{
    bool jugando = true;

    while (jugando)
    {
        JuegoPPT juego(5);
        juego.iniciar();

        cout << "\n========================================" << endl;
        cout << "Quieres jugar de nuevo?" << endl;
        cout << "1. Si" << endl;
        cout << "2. No" << endl;
        cout << "Opcion: ";
        int opcion;
        cin >> opcion;

        if (opcion != 1)
        {
            jugando = false;
            cout << "\nGracias por jugar!" << endl;
        }
    }

    cout << "\nPresiona Enter para salir...";
    cin.ignore();
    cin.get();
    return 0;
}