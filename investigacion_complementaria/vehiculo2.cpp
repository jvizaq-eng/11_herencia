#include <iostream>
#include <string>
#include <vector>
using namespace std;

//CLASE BASE VEHICULO
class Vehiculo {
protected:
    string numeroPlaca; 
    string color;
    string marca;
    float velocimetro;
    bool reservado;   
public:
    Vehiculo(string n, string c, string m, float v);
    virtual ~Vehiculo() {} 
    virtual void mostrarDatos();
    void cambiarVelocidad(float nuevaVelocidad);
    bool estaReservado() const { return reservado; }
    string getPlaca() const { return numeroPlaca; }
    bool reservar();
    bool liberar();
};

Vehiculo::Vehiculo(string n, string c, string m, float v) {
    numeroPlaca = n;
    color = c;
    marca = m;
    velocimetro = v;
    reservado = false; 
}

void Vehiculo::mostrarDatos() {
    cout << "ID/Placa: " << numeroPlaca 
         << " | Marca: " << marca 
         << " | Color: " << color 
         << " | Vel: " << velocimetro << " km/h"
         << " | Estado: " << (reservado ? "[RESERVADO]" : "[DISPONIBLE]") << endl;
}

void Vehiculo::cambiarVelocidad(float nuevaVelocidad) {
    if (nuevaVelocidad >= 0) velocimetro = nuevaVelocidad;
}

bool Vehiculo::reservar() {
    if (!reservado) {
        reservado = true;
        return true;
    }
    return false;
}

bool Vehiculo::liberar() {
    if (reservado) {
        reservado = false;
        return true;
    }
    return false;
}

//CLASES INTERMEDIAS 
// --- TERRESTRE ---
class Terrestre : public Vehiculo {
protected:
    int numeroRuedas;
public:
    Terrestre(string n, string c, string m, float v, int ruedas)
        : Vehiculo(n, c, m, v), numeroRuedas(ruedas) {}
    void mostrarDatos() override {
        Vehiculo::mostrarDatos();
        cout << "  -> Tipo: Terrestre | Ruedas: " << numeroRuedas << endl;
    }
};

// --- AEREO ---
class Aereo : public Vehiculo {
protected:
    float altitudMaxima; 
public:
    Aereo(string n, string c, string m, float v, float altitud)
        : Vehiculo(n, c, m, v), altitudMaxima(altitud) {}
    void mostrarDatos() override {
        Vehiculo::mostrarDatos();
        cout << "  -> Tipo: Aereo | Altitud Max: " << altitudMaxima << " m" << endl;
    }
};

// --- MARITIMO ---
class Maritimo : public Vehiculo {
protected:
    float eslora; 
public:
    Maritimo(string n, string c, string m, float v, float eslora)
        : Vehiculo(n, c, m, v), eslora(eslora) {}
    void mostrarDatos() override {
        Vehiculo::mostrarDatos();
        cout << "  -> Tipo: Maritimo | Eslora: " << eslora << " m" << endl;
    }
};

//CLASES FINALES 
// --- CARRO ---
class Carro : public Terrestre {
private:
    int cantidadPuertas;
    int cantidadPasajeros;
public:
    Carro(string n, string c, string m, float v, int ruedas, int puertas, int pasajeros)
        : Terrestre(n, c, m, v, ruedas), cantidadPuertas(puertas), cantidadPasajeros(pasajeros) {}
    void mostrarDatos() override {
        Terrestre::mostrarDatos();
        cout << "     [CARRO] Puertas: " << cantidadPuertas << " | Capacidad Pasajeros: " << cantidadPasajeros << endl;
    }
};

// --- HELICOPTERO ---
class Helicoptero : public Aereo {
private:
    int numeroHelices;
public:
    Helicoptero(string n, string c, string m, float v, float altitud, int helices)
        : Aereo(n, c, m, v, altitud), numeroHelices(helices) {}

    void mostrarDatos() override {
        Aereo::mostrarDatos();
        cout << "     [HELICOPTERO] Helices/Rotores: " << numeroHelices << endl;
    }
};

// --- LANCHA ---
class Lancha : public Maritimo {
private:
    string tipoMotor; 
public:
    Lancha(string n, string c, string m, float v, float eslora, string motor)
        : Maritimo(n, c, m, v, eslora), tipoMotor(motor) {}
    void mostrarDatos() override {
        Maritimo::mostrarDatos();
        cout << "     [LANCHA] Motor: " << tipoMotor << endl;
    }
};

//PROGRAMA PRINCIPAL 
int main() {
    vector<Vehiculo*> flota;

    for (int i = 1; i <= 10; i++) {
        string placa = "CAR-" + to_string(100 + i);
        flota.push_back(new Carro(placa, "Blanco", "Toyota", 0.0, 4, 4, 5));
    }

    flota.push_back(new Helicoptero("HEL-001", "Negro", "Bell 407", 0.0, 4000.0, 2));

    flota.push_back(new Lancha("LAN-001", "Azul/Blanco", "Yamaha", 0.0, 7.5, "Fuera de borda 200HP"));
    flota.push_back(new Lancha("LAN-002", "Rojo/Blanco", "Bayliner", 0.0, 8.2, "Intraborda 250HP"));

    int opcion;
    string placaBuscada;

    do {
        cout << "\n==========================================" << endl;
        cout << "  SISTEMA DE RESERVAS - FLOTA TURISTICA" << endl;
        cout << "==========================================" << endl;
        cout << "1. Mostrar toda la flota (13 unidades)" << endl;
        cout << "2. Mostrar solo unidades disponibles" << endl;
        cout << "3. Reservar un vehiculo" << endl;
        cout << "4. Liberar (cancelar reserva) de un vehiculo" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "\n--- LISTADO COMPLETO DE LA FLOTA ---" << endl;
                for (Vehiculo* v : flota) {
                    v->mostrarDatos();
                }
                break;

            case 2:
                cout << "\n--- UNIDADES DISPONIBLES ---" << endl;
                for (Vehiculo* v : flota) {
                    if (!v->estaReservado()) {
                        v->mostrarDatos();
                    }
                }
                break;

            case 3:
                cout << "Ingrese la Placa/ID a reservar: ";
                cin >> placaBuscada;
                {
                    bool encontrado = false;
                    for (Vehiculo* v : flota) {
                        if (v->getPlaca() == placaBuscada) {
                            encontrado = true;
                            if (v->reservar()) {
                                cout << ">> EXITO: La unidad " << placaBuscada << " ha sido reservada." << endl;
                            } else {
                                cout << ">> ERROR: La unidad " << placaBuscada << " ya se encuentra reservada." << endl;
                            }
                            break;
                        }
                    }
                    if (!encontrado) cout << ">> ERROR: No se encontro ninguna unidad con esa placa." << endl;
                }
                break;

            case 4:
                cout << "Ingrese la Placa/ID a liberar: ";
                cin >> placaBuscada;
                {
                    bool encontrado = false;
                    for (Vehiculo* v : flota) {
                        if (v->getPlaca() == placaBuscada) {
                            encontrado = true;
                            if (v->liberar()) {
                                cout << ">> EXITO: La unidad " << placaBuscada << " ahora esta disponible." << endl;
                            } else {
                                cout << ">> AVISO: La unidad " << placaBuscada << " no estaba reservada." << endl;
                            }
                            break;
                        }
                    }
                    if (!encontrado) cout << ">> ERROR: No se encontro ninguna unidad con esa placa." << endl;
                }
                break;

            case 0:
                cout << "Saliendo del sistema..." << endl;
                break;

            default:
                cout << "Opcion no valida." << endl;
        }
    } while (opcion != 0);

    for (Vehiculo* v : flota) {
        delete v;
    }
    flota.clear();

    return 0;
}
