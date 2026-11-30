#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

#include "tinyxml2.h"

using namespace std;
using namespace tinyxml2;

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

bool guardarRegistroEnXml(const string& archivo, const Registro& reg) {
    XMLDocument documento;
    if (documento.LoadFile(archivo.c_str()) != XML_SUCCESS) {
        cerr << "No se pudo abrir el archivo XML para guardar los cambios.\n";
        return false;
    }

    XMLElement* registroXML = documento.FirstChildElement("registro");
    if (registroXML == nullptr) {
        cerr << "No se encontro el elemento registro para actualizar.\n";
        return false;
    }

    XMLElement* elementoId = registroXML->FirstChildElement("id");
    if (elementoId == nullptr) {
        elementoId = documento.NewElement("id");
        registroXML->InsertFirstChild(elementoId);
    }
    elementoId->SetText(reg.getId());

    XMLElement* elementoNombre = registroXML->FirstChildElement("nombre");
    if (elementoNombre == nullptr) {
        elementoNombre = documento.NewElement("nombre");
        registroXML->InsertAfterChild(elementoId, elementoNombre);
    }
    elementoNombre->SetText(reg.getNombre().c_str());

    XMLElement* arregloFijo = registroXML->FirstChildElement("arregloFijo");
    if (arregloFijo == nullptr) {
        arregloFijo = documento.NewElement("arregloFijo");
        registroXML->InsertEndChild(arregloFijo);
    }
    arregloFijo->DeleteChildren();
    for (int valor : reg.getArregloFijo()) {
        XMLElement* item = documento.NewElement("valor");
        item->SetText(valor);
        arregloFijo->InsertEndChild(item);
    }

    XMLElement* arregloDinamico = registroXML->FirstChildElement("arregloDinamico");
    if (arregloDinamico == nullptr) {
        arregloDinamico = documento.NewElement("arregloDinamico");
        registroXML->InsertEndChild(arregloDinamico);
    }
    arregloDinamico->DeleteChildren();
    for (int valor : reg.getArregloDinamico()) {
        XMLElement* item = documento.NewElement("valor");
        item->SetText(valor);
        arregloDinamico->InsertEndChild(item);
    }

    if (documento.SaveFile(archivo.c_str()) != XML_SUCCESS) {
        cerr << "No se pudo guardar el archivo XML actualizado.\n";
        return false;
    }

    return true;
}

int main() {
    string archivo = pedirArchivo(".xml");

    XMLDocument documento;
    if (documento.LoadFile(archivo.c_str()) != XML_SUCCESS) {
        cerr << "No se pudo abrir o leer el archivo XML.\n";
        return 1;
    }

    XMLElement* registroXML = documento.FirstChildElement("registro");
    if (registroXML == nullptr) {
        cerr << "No se encontro el elemento registro.\n";
        return 1;
    }

    XMLElement* elementoId = registroXML->FirstChildElement("id");
    int idLeido;

    if (elementoId == nullptr ||
        elementoId->QueryIntText(&idLeido) != XML_SUCCESS) {
        cerr << "No se pudo leer el ID.\n";
        return 1;
    }

    XMLElement* elementoNombre = registroXML->FirstChildElement("nombre");
    if (elementoNombre == nullptr || elementoNombre->GetText() == nullptr) {
        cerr << "No se pudo leer el nombre.\n";
        return 1;
    }
    string nombreLeido = elementoNombre->GetText();

    array<int, 3> fijoLeido;
    XMLElement* arregloFijo = registroXML->FirstChildElement("arregloFijo");
    if (arregloFijo == nullptr) {
        cerr << "No se encontro el arreglo fijo.\n";
        return 1;
    }

    XMLElement* valorXML = arregloFijo->FirstChildElement("valor");
    for (int i = 0; i < 3; i++) {
        if (valorXML == nullptr ||
            valorXML->QueryIntText(&fijoLeido[i]) != XML_SUCCESS) {
            cerr << "Los valores del arreglo fijo son invalidos.\n";
            return 1;
        }
        valorXML = valorXML->NextSiblingElement("valor");
    }

    vector<int> dinamicoLeido;
    XMLElement* arregloDinamico =
        registroXML->FirstChildElement("arregloDinamico");

    if (arregloDinamico == nullptr) {
        cerr << "No se encontro el arreglo dinamico.\n";
        return 1;
    }

    valorXML = arregloDinamico->FirstChildElement("valor");
    while (valorXML != nullptr) {
        int valor;
        if (valorXML->QueryIntText(&valor) != XML_SUCCESS) {
            cerr << "Un valor del arreglo dinamico es invalido.\n";
            return 1;
        }
        dinamicoLeido.push_back(valor);
        valorXML = valorXML->NextSiblingElement("valor");
    }

    Registro leido(idLeido, nombreLeido, fijoLeido, dinamicoLeido);
    mostrarRegistro(leido);

    cout << "\nDeseas editar este archivo? (s/n): ";
    string respuesta;
    getline(cin, respuesta);

    if (!respuesta.empty() && (respuesta[0] == 's' || respuesta[0] == 'S')) {
        editarRegistro(leido);
        if (!guardarRegistroEnXml(archivo, leido)) {
            return 1;
        }
        cout << "\nArchivo XML actualizado correctamente.\n";
        mostrarRegistro(leido);
    } else {
        cout << "\nNo se realizaron cambios.\n";
    }

    return 0;
}
