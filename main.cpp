#include <iostream>  // Permite la entrada y salida de datos en la consola (como usar std::cout y std::cin)
#include <fstream>   // Permite trabajar con archivos (lectura y escritura de archivos de texto)
#include <string>    // Permite usar y manipular cadenas de texto (el tipo de datos std::string)
#include <algorithm>

using namespace std;

// ============================================================================
// ESTRUCTURA 1: DICCIONARIO / TABLA HASH (Requisito 4 del Proyecto)
// ============================================================================

// Estructura contenedora con las propiedades internas de cada celda del mapa
struct InfoUbicacion {
    string nombre;         // Identificador del nodo (ej: "cueva", "playa")
    string pista;          // Pista oculta asignada a este punto geográfico
    bool visitado;         // Bandera de control para algoritmos de exploración

    InfoUbicacion() : nombre(""), pista(""), visitado(false) {}
    InfoUbicacion(string n, string p) : nombre(n), pista(p), visitado(false) {}
};

// Nodo de desbordamiento para el encadenamiento por colisiones en la Tabla Hash
struct NodoHash {
    InfoUbicacion datos;
    NodoHash* siguiente;
    NodoHash(InfoUbicacion d) : datos(d), siguiente(nullptr) {}
};

class TablaHashUbicaciones {
private:
    static const int TAMANO = 17; // Tamaño primo para reducir colisiones analíticas
    NodoHash* tabla[TAMANO];

    // Algoritmo Hash básico por método de división
    int calcularHash(string clave) {
        int suma = 0;
        for (char c : clave) suma += tolower(c);
        return suma % TAMANO;
    }

public:
    TablaHashUbicaciones() {
        for (int i = 0; i < TAMANO; i++) tabla[i] = nullptr;
    }

    ~TablaHashUbicaciones() {
        for (int i = 0; i < TAMANO; i++) {
            NodoHash* actual = tabla[i];
            while (actual != nullptr) {
                NodoHash* aux = actual;
                actual = actual->siguiente;
                delete aux;
            }
        }
    }

    // Registra la ubicación y su pista de forma totalmente silenciosa
    void insertar(string nombre, string pista) {
        int indice = calcularHash(nombre);
        NodoHash* actual = tabla[indice];
        while (actual != nullptr) {
            if (actual->datos.nombre == nombre) {
                actual->datos.pista = pista;
                return;
            }
            actual = actual->siguiente;
        }
        InfoUbicacion nuevaUbi(nombre, pista);
        NodoHash* nuevoNodo = new NodoHash(nuevaUbi);
        nuevoNodo->siguiente = tabla[indice];
        tabla[indice] = nuevoNodo;
    }

    // Retorna una referencia directa al objeto almacenado en la tabla
    InfoUbicacion* buscar(string nombre) {
        int indice = calcularHash(nombre);
        NodoHash* actual = tabla[indice];
        while (actual != nullptr) {
            if (actual->datos.nombre == nombre) return &(actual->datos);
            actual = actual->siguiente;
        }
        return nullptr;
    }

    // Resetea el estado de visita de todas las ubicaciones para nuevas búsquedas
    void limpiarVisitas() {
        for (int i = 0; i < TAMANO; i++) {
            NodoHash* actual = tabla[i];
            while (actual != nullptr) {
                actual->datos.visitado = false;
                actual = actual->siguiente;
            }
        }
    }
};

// ============================================================================
// ESTRUCTURA 2: LISTA ENLAZADA SIMPLE (Requisito 5 del Proyecto)
// ============================================================================

// Nodo utilizado para retener el historial ordenado del camino óptimo
struct NodoLista {
    string ubicacion;
    NodoLista* siguiente;
    NodoLista(string u) : ubicacion(u), siguiente(nullptr) {}
};

class ListaCamino {
private:
    NodoLista* primero;
    NodoLista* ultimo;

public:
    ListaCamino() : primero(nullptr), ultimo(nullptr) {}

    ~ListaCamino() {
        NodoLista* actual = primero;
        while (actual != nullptr) {
            NodoLista* aux = actual;
            actual = actual->siguiente;
            delete aux;
        }
    }

    // Inserta un elemento al final de la lista para conservar el orden cronológico
    void insertarAlFinal(string u) {
        NodoLista* nuevo = new NodoLista(u);
        if (primero == nullptr) {
            primero = nuevo;
            ultimo = nuevo;
        } else {
            ultimo->siguiente = nuevo;
            ultimo = nuevo;
        }
    }

    // Devuelve la cabeza de la lista para permitir su lectura desde la interfaz
    NodoLista* obtenerPrimero() { return primero; }
};

// ============================================================================
// ESTRUCTURA 3: COLA MANUAL (Requisito 3 del Proyecto)
// ============================================================================

// Nodo utilizado por la estructura FIFO (First In, First Out)
struct NodoCola {
    string nombreUbicacion;
    NodoCola* siguiente;
    NodoCola(string n) : nombreUbicacion(n), siguiente(nullptr) {}
};

class ColaExploracion {
private:
    NodoCola* frente;
    NodoCola* finalCola;

public:
    ColaExploracion() : frente(nullptr), finalCola(nullptr) {}

    ~ColaExploracion() {
        while (!estaVacia()) desencolar();
    }

    bool estaVacia() { return frente == nullptr; }

    // Encola un elemento al final de la cola
    void encolar(string n) {
        NodoCola* nuevo = new NodoCola(n);
        if (estaVacia()) {
            frente = nuevo;
            finalCola = nuevo;
        } else {
            finalCola->siguiente = nuevo;
            finalCola = nuevo;
        }
    }

    // Desencola y retorna el elemento que está al frente
    string desencolar() {
        if (estaVacia()) return "";
        Keep: NodoCola* temp = frente;
        string valor = temp->nombreUbicacion;
        frente = frente->siguiente;
        if (frente == nullptr) finalCola = nullptr;
        delete temp;
        return valor;
    }
};

// ============================================================================
// ESTRUCTURA 4: ÁRBOL DE DECISIONES BINARIO (Requisito 2 del Proyecto)
// ============================================================================

// Nodo de decisión semántica alfabética
struct NodoDecision {
    string palabraClave;       // Palabra clave extraída de las pistas
    string respuestaAccion;    // Qué camino tomar si se acepta la decisión
    NodoDecision* izquierdo;
    NodoDecision* derecho;

    NodoDecision(string pc, string ra) : palabraClave(pc), respuestaAccion(ra), izquierdo(nullptr), derecho(nullptr) {}
};

class ArbolDecisiones {
private:
    NodoDecision* raiz;

    // Inserción ordenada recursiva tipo BST para clasificar las palabras clave
    NodoDecision* insertarRecursivo(NodoDecision* nodo, string pc, string ra) {
        if (nodo == nullptr) return new NodoDecision(pc, ra);
        if (pc < nodo->palabraClave) nodo->izquierdo = insertarRecursivo(nodo->izquierdo, pc, ra);
        else if (pc > nodo->palabraClave) nodo->derecho = insertarRecursivo(nodo->derecho, pc, ra);
        return nodo;
    }

    // Búsqueda logarítmica de la acción correspondiente según la palabra clave hallada
    string buscarRecursivo(NodoDecision* nodo, string pc) {
        if (nodo == nullptr) return "";
        if (nodo->palabraClave == pc) return nodo->respuestaAccion;
        if (pc < nodo->palabraClave) return buscarRecursivo(nodo->izquierdo, pc);
        return buscarRecursivo(nodo->derecho, pc);
    }

    void destruirArbol(NodoDecision* nodo) {
        if (nodo != nullptr) {
            destruirArbol(nodo->izquierdo);
            destruirArbol(nodo->derecho);
            delete nodo;
        }
    }

public:
    ArbolDecisiones() : raiz(nullptr) {}
    ~ArbolDecisiones() { destruirArbol(raiz); }

    void entrenar(string pc, string ra) { raiz = insertarRecursivo(raiz, pc, ra); }
    string evaluarPista(string pc) { return buscarRecursivo(raiz, pc); }
};

// ============================================================================
// ESTRUCTURA 5: GRAFO - MAPA DE LA ISLA (Requisito 1 del Proyecto)
// ============================================================================

struct Arista {
    string destino;
    int costo;
    Arista* siguiente;
    Arista(string d, int c) : destino(d), costo(c), siguiente(nullptr) {}
};

struct Vertice {
    string nombre;
    Arista* listaCaminos;
    Vertice* siguiente;
    Vertice(string n) : nombre(n), listaCaminos(nullptr), siguiente(nullptr) {}
};

class GrafoIsla {
private:
    Vertice* cabezaGrafo;

    Vertice* buscarVertice(string nombre) {
        Vertice* actual = cabezaGrafo;
        while (actual != nullptr) {
            if (actual->nombre == nombre) return actual;
            actual = actual->siguiente;
        }
        return nullptr;
    }

public:
    GrafoIsla() : cabezaGrafo(nullptr) {}

    ~GrafoIsla() {
        Vertice* vActual = cabezaGrafo;
        while (vActual != nullptr) {
            Arista* aActual = vActual->listaCaminos;
            while (aActual != nullptr) {
                Arista* aAux = aActual;
                aActual = aActual->siguiente;
                delete aAux;
            }
            Vertice* vAux = vActual;
            vActual = vActual->siguiente;
            delete vAux;
        }
    }

    void agregarVertice(string nombre) {
        if (buscarVertice(nombre) != nullptr) return;
        Vertice* nuevo = new Vertice(nombre);
        nuevo->siguiente = cabezaGrafo;
        cabezaGrafo = nuevo;
    }

    void agregarArista(string origen, string destino, int costo) {
        agregarVertice(origen);
        agregarVertice(destino);
        Vertice* vOrigen = buscarVertice(origen);
        if (vOrigen == nullptr) return;

        Arista* nuevaRuta = new Arista(destino, costo);
        nuevaRuta->siguiente = vOrigen->listaCaminos;
        vOrigen->listaCaminos = nuevaRuta;
    }

    // Tarea 1: Lector e intérprete lógico del archivo de mapa sin emitir couts
    bool cargarMapaDesdeArchivo(string nombreArchivo) {
        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) return false;
        string linea;
        while (getline(archivo, linea)) {
            size_t p1 = linea.find(';');
            size_t p2 = linea.find(';', p1 + 1);
            if (p1 != string::npos && p2 != string::npos) {
                string orig = linea.substr(0, p1);
                string dest = linea.substr(p1 + 1, p2 - p1 - 1);
                int cost = stoi(linea.substr(p2 + 1));
                agregarArista(orig, dest, cost);
            }
        }
        archivo.close();
        return true;
    }

    // MODIFICADO: Genera el archivo DOT y prueba las rutas absolutas de Graphviz
    void mostrarGrafo() {
        Vertice* vActual = cabezaGrafo;
        if (vActual == nullptr) {
            cout << "[AVISO] El mapa esta vacio. Primero carga los datos (Opcion 1).\n";
            return;
        }

        ofstream archivoDot("mapa_interactivo.dot");
        if (!archivoDot.is_open()) {
            cout << "[ERR] No se pudo generar el archivo base del grafico.\n";
            return;
        }

        // Configuración estética del gráfico (Esferas celestes)
        archivoDot << "digraph MapaIsla {\n";
        archivoDot << "    node [shape=circle, style=filled, fillcolor=lightblue, fontname=\"Arial\", fontcolor=black, penwidth=2];\n";
        archivoDot << "    edge [fontname=\"Arial\", fontsize=10, color=gray50, penwidth=1.5];\n";

        while (vActual != nullptr) {
            Arista* aActual = vActual->listaCaminos;
            while (aActual != nullptr) {
                archivoDot << "    \"" << vActual->nombre << "\" -> \"" << aActual->destino
                           << "\" [label=\"" << aActual->costo << "\"];\n";
                aActual = aActual->siguiente;
            }
            vActual = vActual->siguiente;
        }
        archivoDot << "}\n";
        archivoDot.close();

        cout << "[OK] Archivo 'mapa_interactivo.dot' generado con exito.\n";
        cout << "[PROCESANDO] Renderizando imagen de esferas... Por favor espera.\n";

        // Intento 1: Ejecutar usando la ruta de instalación de Winget en el perfil local
        int resultado = system("\"\"%USERPROFILE%\\AppData\\Local\\Modules\\Graphviz\\bin\\dot.exe\" -Tpng mapa_interactivo.dot -o mapa_visual.png\"");

        // Intento 2: Si el primero falla, se intenta la ruta global de Archivos de Programa
        if (resultado != 0) {
            resultado = system("\"\"C:\\Program Files\\Graphviz\\bin\\dot.exe\" -Tpng mapa_interactivo.dot -o mapa_visual.png\"");
        }

        if (resultado == 0) {
            cout << "[EXITO] Grafico de esferas generado. Abre el archivo 'mapa_visual.png' en la barra lateral del proyecto.\n";
        } else {
            cout << "[ERR] Windows sigue sin ubicar el ejecutable de Graphviz automáticamente.\n";
            cout << "Pásele el archivo 'mapa_interactivo.dot' a una herramienta web como edotor.net para ver el dibujo de inmediato.\n";
        }
    }

    // Tarea 2: Algoritmo BFS que utiliza la Cola manual y retorna la ruta en una Lista Enlazada
    ListaCamino* encontrarCaminoBFS(string inicio, string destino, TablaHashUbicaciones* hashUbi) {
        if (buscarVertice(inicio) == nullptr || buscarVertice(destino) == nullptr) return nullptr;

        hashUbi->limpiarVisitas(); // Limpiamos visitas previas en la tabla hash de control
        ColaExploracion cola;
        ListaCamino* caminoFinal = new ListaCamino();

        cola.encolar(inicio);
        InfoUbicacion* ubiInicio = hashUbi->buscar(inicio);
        if (ubiInicio != nullptr) ubiInicio->visitado = true;

        // Bucle de control por amplitud FIFO
        while (!cola.estaVacia()) {
            string actual = cola.desencolar();
            caminoFinal->insertarAlFinal(actual); // Registramos el paso dado en nuestra lista enlazada

            if (actual == destino) return caminoFinal; // ¡Meta alcanzada!

            Vertice* vActual = buscarVertice(actual);
            if (vActual != nullptr) {
                Arista* caminoSiguiente = vActual->listaCaminos;
                while (caminoSiguiente != nullptr) {
                    InfoUbicacion* infDest = hashUbi->buscar(caminoSiguiente->destino);
                    if (infDest != nullptr && !infDest->visitado) {
                        infDest->visitado = true;
                        cola.encolar(caminoSiguiente->destino);
                    }
                    caminoSiguiente = caminoSiguiente->siguiente;
                }
            }
        }
        return caminoFinal;
    }
};

// ============================================================================
// FUNCIONES AUXILIARES DE CARGA SINTÁCTICA PARA EL ENFORNO
// ============================================================================

bool cargarPistasYArbol(string nombreArchivo, TablaHashUbicaciones& hash, ArbolDecisiones& arbol) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) return false;
    string linea;
    while (getline(archivo, linea)) {
        size_t p1 = linea.find(';');
        size_t p2 = linea.find(';', p1 + 1);
        if (p1 != string::npos && p2 != string::npos) {
            string ubi = linea.substr(0, p1);
            string pist = linea.substr(p1 + 1, p2 - p1 - 1);
            string clave = linea.substr(p2 + 1);

            hash.insertar(ubi, pist);
            arbol.entrenar(clave, ubi);       // Entrenamos al Árbol Binario de decisión semántica
        }
    }
    archivo.close();
    return true;
}

// Tarea 5: Exportador de rutas limpias a un archivo físico secundario
// CORREGIDO: El espacio del nombre se ha solucionado para que compile perfecto
bool guardarRutaEnArchivo(string nombreArchivo, ListaCamino* camino) {
    if (camino == nullptr) return false;
    ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) return false;

    Keep: NodoLista* nodo = camino->obtenerPrimero();
    archivo << "--- SECUENCIA CORRECTA DE EXPLORACION ENCONTRADA ---\n";
    while (nodo != nullptr) {
        archivo << "-> " << nodo->ubicacion << "\n";
        nodo = nodo->siguiente;
    }
    archivo.close();
    return true;
}

// ============================================================================
// FLUJO Y MENÚ INTERACTIVO (Único lugar con couts/cins)
// ============================================================================

int main() {
    GrafoIsla mapaIsla;
    TablaHashUbicaciones hashUbicaciones;
    ArbolDecisiones arbolPistas;
    ListaCamino* rutaOptima = nullptr;

    int opcion;
    string palabraClave, ubiBuscada;

    do {
        cout << "\n=============================================\n";
        cout << "        EL TESORO DEL PIRATA - GRAFOS        \n";
        cout << "=============================================\n";
        cout << "1. Cargar datos desde archivos (mapa.txt / pistas.txt)\n";
        cout << "2. Resolver mapa e interpretar pistas (BFS + Arbol)\n";
        cout << "3. Consultar datos de un lugar en la Tabla Hash\n";
        cout << "4. Analizar palabra clave suelta en el Arbol de Decision\n";
        cout << "5. Guardar secuencia de escape en archivo externo\n";
        cout << "6. Ver recorrido completo del grafo (Esferas PNG)\n";
        cout << "7. Salir\n";
        cout << "Elija una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1:
                if (mapaIsla.cargarMapaDesdeArchivo("mapa.txt") &&
                    cargarPistasYArbol("pistas.txt", hashUbicaciones, arbolPistas)) {
                    cout << "[OK] Grafo, Tabla Hash y Arbol cargados correctamente.\n";
                } else {
                    cout << "[ERR] Comprueba que 'mapa.txt' y 'pistas.txt' esten en la carpeta raiz.\n";
                }
                break;

            case 2:
                rutaOptima = mapaIsla.encontrarCaminoBFS("playa", "tesoro", &hashUbicaciones);
                if (rutaOptima != nullptr && rutaOptima->obtenerPrimero() != nullptr) {
                    cout << "[EXITO] El algoritmo trazo la siguiente ruta:\n";
                    NodoLista* aux = rutaOptima->obtenerPrimero();
                    while (aux != nullptr) {
                        cout << " -> " << aux->ubicacion;
                        InfoUbicacion* inf = hashUbicaciones.buscar(aux->ubicacion);
                        if (inf != nullptr) cout << " (Pista: " << inf->pista << ")";
                        cout << "\n";
                        aux = aux->siguiente;
                    }
                } else {
                    cout << "[AVISO] No se pudo hallar una secuencia de caminos viable.\n";
                }
                break;

            case 3:
                cout << "Ingrese el nombre del lugar a consultar (ej: cueva): ";
                getline(cin, ubiBuscada);
                {
                    InfoUbicacion* inf = hashUbicaciones.buscar(ubiBuscada);
                    if (inf != nullptr) {
                        cout << "Lugar: " << inf->nombre << "\n";
                        cout << "Pista Asignada: " << inf->pista << "\n";
                    } else {
                        cout << "[AVISO] Ese lugar no esta registrado en la Tabla Hash.\n";
                    }
                }
                break;

            case 4:
                cout << "Introduce una palabra clave para ver que lugar deduce el arbol: ";
                getline(cin, palabraClave);
                {
                    string deduccion = arbolPistas.evaluarPista(palabraClave);
                    if (deduccion != "") {
                        cout << "[ARBOL DE DECISION]: La palabra '" << palabraClave << "' apunta a: " << deduccion << "\n";
                    } else {
                        cout << "[ARBOL DE DECISION]: Palabra desconocida, no se puede deducir ruta.\n";
                    }
                }
                break;

            case 5:
                if (rutaOptima != nullptr) {
                    if (guardarRutaEnArchivo("resultado_ruta.txt", rutaOptima)) {
                        cout << "[OK] Secuencia guardada con exito en 'resultado_ruta.txt'.\n";
                    } else {
                        cout << "[ERR] No se pudo escribir el archivo de salida.\n";
                    }
                } else {
                    cout << "[AVISO] Primero debes ejecutar la opcion 2 para generar una ruta.\n";
                }
                break;

            case 6:
                mapaIsla.mostrarGrafo();
                break;

            case 7:
                cout << "Liberando memoria dinamica de las estructuras... Saliendo.\n";
                if (rutaOptima != nullptr) delete rutaOptima;
                break;

            default:
                cout << "[!] Opcion invalida.\n";
        }
    } while (opcion != 7);

    return 0;
}