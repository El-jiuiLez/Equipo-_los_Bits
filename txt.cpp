#include <algorithm>
#include <array>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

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

bool guardarRegistroEnTxt(const string& archivo, const Registro& reg) {
    ofstream salida(archivo);
    if (!salida) {
        cerr << "No se pudo abrir el archivo para guardar los cambios.\n";
        return false;
    }

    salida << "id " << reg.getId() << "\n";
    salida << "nombre " << quoted(reg.getNombre()) << "\n";
    salida << "fijo";
    for (int valor : reg.getArregloFijo()) {
        salida << " " << valor;
    }
    salida << "\n";

    salida << "dinamico " << reg.getArregloDinamico().size();
    for (int valor : reg.getArregloDinamico()) {
        salida << " " << valor;
    }
    salida << "\n";

    return static_cast<bool>(salida);
}

int main() {
    string archivo = pedirArchivo(".txt");

    ifstream entrada(archivo);
    if (!entrada) {
        cerr << "No se pudo abrir el archivo.\n";
        return 1;
    }

    string etiqueta;
    int idLeido;
    string nombreLeido;
    array<int, 3> fijoLeido;
    vector<int> dinamicoLeido;
    int cantidad;

    if (!(entrada >> etiqueta >> idLeido) || etiqueta != "id") {
        cerr << "No se encontro la etiqueta id o su valor es invalido.\n";
        return 1;
    }

    if (!(entrada >> etiqueta >> quoted(nombreLeido)) || etiqueta != "nombre") {
        cerr << "No se encontro la etiqueta nombre o su valor es invalido.\n";
        return 1;
    }

    if (!(entrada >> etiqueta) || etiqueta != "fijo") {
        cerr << "No se encontro la etiqueta fijo.\n";
        return 1;
    }

    for (int& valor : fijoLeido) {
        if (!(entrada >> valor)) {
            cerr << "Los valores del arreglo fijo son invalidos.\n";
            return 1;
        }
    }

    if (!(entrada >> etiqueta >> cantidad) || etiqueta != "dinamico" ||
        cantidad < 0) {
        cerr << "La etiqueta o cantidad del arreglo dinamico es invalida.\n";
        return 1;
    }

    for (int i = 0; i < cantidad; i++) {
        int valor;
        if (!(entrada >> valor)) {
            cerr << "Faltan valores del arreglo dinamico.\n";
            return 1;
        }
        dinamicoLeido.push_back(valor);
    }

    entrada.close();

    Registro leido(idLeido, nombreLeido, fijoLeido, dinamicoLeido);
    mostrarRegistro(leido);

    cout << "\nDeseas editar este archivo? (s/n): ";
    string respuesta;
    getline(cin, respuesta);

    if (!respuesta.empty() && (respuesta[0] == 's' || respuesta[0] == 'S')) {
        editarRegistro(leido);
        if (!guardarRegistroEnTxt(archivo, leido)) {
            return 1;
        }
        cout << "\nArchivo actualizado correctamente.\n";
        mostrarRegistro(leido);
    } else {
        cout << "\nNo se realizaron cambios.\n";
    }

    return 0;
}
