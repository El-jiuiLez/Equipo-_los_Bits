#include <algorithm>
#include <array>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

class Registro {
private:
    int id;
    string nombre;
    array<int, 3> arregloFijo;
    vector<int> arregloDinamico;

public:
    Registro(int id, string nombre, array<int, 3> fijo, vector<int> dinamico)
        : id(id), nombre(nombre),
          arregloFijo(fijo), arregloDinamico(dinamico) {}

    int getId() const { return id; }
    const string& getNombre() const { return nombre; }
    const array<int, 3>& getArregloFijo() const { return arregloFijo; }
    const vector<int>& getArregloDinamico() const { return arregloDinamico; }

    void setId(int nuevoId) { id = nuevoId; }
    void setNombre(const string& nuevoNombre) { nombre = nuevoNombre; }
    void setArregloFijo(const array<int, 3>& nuevoFijo) { arregloFijo = nuevoFijo; }
    void setArregloDinamico(const vector<int>& nuevoDinamico) { arregloDinamico = nuevoDinamico; }
};

string pedirArchivo(const string& extensionValida) {
    string archivo;

    while (true) {
        cout << "Ingresa el nombre del archivo con extension "
             << extensionValida << ": ";
        getline(cin, archivo);

        string nombreMinusculas = archivo;
        string extensionMinusculas = extensionValida;

        transform(nombreMinusculas.begin(), nombreMinusculas.end(),
                  nombreMinusculas.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });

        transform(extensionMinusculas.begin(), extensionMinusculas.end(),
                  extensionMinusculas.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });

        bool extensionCorrecta =
            nombreMinusculas.size() > extensionMinusculas.size() &&
            nombreMinusculas.compare(
                nombreMinusculas.size() - extensionMinusculas.size(),
                extensionMinusculas.size(),
                extensionMinusculas
            ) == 0;

        if (extensionCorrecta) {
            return archivo;
        }

        cout << "Extension no valida. Debe terminar en "
             << extensionValida << ". Intenta de nuevo.\n";
    }
}

void mostrarRegistro(const Registro& reg) {
    cout << "\nDatos actuales:\n";
    cout << "ID: " << reg.getId() << "\n";
    cout << "Nombre: " << reg.getNombre() << "\n";
    cout << "Arreglo fijo: ";
    for (int valor : reg.getArregloFijo()) cout << valor << " ";
    cout << "\nArreglo dinamico: ";
    for (int valor : reg.getArregloDinamico()) cout << valor << " ";
    cout << "\n";
}

void editarRegistro(Registro& reg) {
    string entradaTexto;
    int nuevoId = reg.getId();
    string nuevoNombre = reg.getNombre();
    array<int, 3> nuevoFijo = reg.getArregloFijo();
    vector<int> nuevoDinamico = reg.getArregloDinamico();

    cout << "\n--- Editar registro (deja vacio y presiona Enter para mantener) ---\n";

    cout << "Nuevo ID (" << nuevoId << "): ";
    getline(cin, entradaTexto);
    if (!entradaTexto.empty()) {
        nuevoId = stoi(entradaTexto);
    }

    cout << "Nuevo nombre (" << nuevoNombre << "): ";
    getline(cin, entradaTexto);
    if (!entradaTexto.empty()) {
        nuevoNombre = entradaTexto;
    }

    for (size_t i = 0; i < nuevoFijo.size(); i++) {
        cout << "Arreglo fijo [" << i << "] (" << nuevoFijo[i] << "): ";
        getline(cin, entradaTexto);
        if (!entradaTexto.empty()) {
            nuevoFijo[i] = stoi(entradaTexto);
        }
    }

    cout << "Cantidad de elementos del arreglo dinamico (" << nuevoDinamico.size() << "): ";
    getline(cin, entradaTexto);
    if (!entradaTexto.empty()) {
        int nuevaCantidad = stoi(entradaTexto);
        if (nuevaCantidad >= 0) {
            nuevoDinamico.clear();
            for (int i = 0; i < nuevaCantidad; i++) {
                cout << "Elemento dinamico [" << i << "]: ";
                getline(cin, entradaTexto);
                nuevoDinamico.push_back(stoi(entradaTexto));
            }
        }
    }

    reg.setId(nuevoId);
    reg.setNombre(nuevoNombre);
    reg.setArregloFijo(nuevoFijo);
    reg.setArregloDinamico(nuevoDinamico);
}

bool guardarRegistroEnJson(const string& archivo, const Registro& reg) {
    json datos;
    ifstream lecturaPrevia(archivo);
    if (lecturaPrevia) {
        try {
            lecturaPrevia >> datos;
        } catch (const json::exception&) {
            datos = json::object();
        }
    }
    if (!datos.is_object()) {
        datos = json::object();
    }

    datos["id"] = reg.getId();
    datos["nombre"] = reg.getNombre();
    datos["arregloFijo"] = reg.getArregloFijo();
    datos["arregloDinamico"] = reg.getArregloDinamico();

    ofstream salida(archivo);
    if (!salida) {
        cerr << "No se pudo abrir el archivo JSON para guardar los cambios.\n";
        return false;
    }

    salida << datos.dump(4) << "\n";
    return static_cast<bool>(salida);
}

int main() {
    string archivo = pedirArchivo(".json");

    ifstream entrada(archivo);
    if (!entrada) {
        cerr << "No se pudo abrir el archivo JSON.\n";
        return 1;
    }

    json datos;

    try {
        entrada >> datos;
    } catch (const json::parse_error& error) {
        cerr << "El archivo no contiene un JSON valido: "
             << error.what() << "\n";
        return 1;
    }
    entrada.close();

    try {
        int idLeido = datos.at("id").get<int>();
        string nombreLeido = datos.at("nombre").get<string>();
        array<int, 3> fijoLeido =
            datos.at("arregloFijo").get<array<int, 3>>();
        vector<int> dinamicoLeido =
            datos.at("arregloDinamico").get<vector<int>>();

        Registro leido(idLeido, nombreLeido, fijoLeido, dinamicoLeido);
        mostrarRegistro(leido);

        cout << "\nDeseas editar este archivo? (s/n): ";
        string respuesta;
        getline(cin, respuesta);

        if (!respuesta.empty() && (respuesta[0] == 's' || respuesta[0] == 'S')) {
            editarRegistro(leido);
            if (!guardarRegistroEnJson(archivo, leido)) {
                return 1;
            }
            cout << "\nArchivo JSON actualizado correctamente.\n";
            mostrarRegistro(leido);
        } else {
            cout << "\nNo se realizaron cambios.\n";
        }
    } catch (const json::exception& error) {
        cerr << "Faltan datos o tienen un formato incorrecto: "
             << error.what() << "\n";
        return 1;
    }

    return 0;
}
