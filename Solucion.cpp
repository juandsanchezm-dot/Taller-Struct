#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

// ======= Ejercicio 1: Producto con constructores e inicializadores =======
struct Producto {
    string nombre;
    double precio = 0.0;
    int stock = 0;

    // Constructor que acepta nombre y opcionalmente precio y stock
    Producto(const string& n, double p = 0.0, int s = 0)
        : nombre(n), precio(p), stock(s) {}
    // Constructor por defecto (permite inicializar arrays sin parámetros)
    Producto() = default;
};

// ======= Ejercicio 2: Métodos const y validación =======
struct Producto_modificado {
    string nombre;
    double precio = 0.0;
    int stock = 0;

    Producto_modificado() = default;
    Producto_modificado(const string& n, double p = 0.0, int s = 0)
        : nombre(n), precio(p), stock(s) {}

    bool disponible() const {
        return stock > 0;
    }
    bool esValido() const {
        return precio >= 0.0 && !nombre.empty();
    }
};

// Función auxiliar: devuelve copia de string en minúsculas
string toMinusculas(const string& s) {
    string r;
    r.reserve(s.size());
    for (char c : s) r.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    return r;
}

// ======= Ejercicio 3: operadores == y < =======
// Igualdad por nombre (ignorando mayúsculas/minúsculas)
bool operator==(const Producto& a, const Producto& b) {
    return toMinusculas(a.nombre) == toMinusculas(b.nombre);
}

// Orden por precio ascendente; si precio igual, por nombre (ignorar mayúsculas)
bool operator<(const Producto& a, const Producto& b) {
    if (a.precio != b.precio) return a.precio < b.precio;
    return toMinusculas(a.nombre) < toMinusculas(b.nombre);
}

// ======= Ejercicio 4: Polinomio =======
struct Polinomio {
    vector<double> coeficientes; // coef[i] corresponde a x^i
    Polinomio() = default;
    Polinomio(const vector<double>& coefs) : coeficientes(coefs) {}

    double evaluar(double x) const {
        double resultado = 0.0;
        double potencia = 1.0;
        for (size_t i = 0; i < coeficientes.size(); ++i) {
            resultado += coeficientes[i] * potencia;
            potencia *= x;
        }
        return resultado;
    }
};

// ======= Ejercicio 5: Inventario más complejo (Artículo) =======
struct Articulo {
    string nombre;
    int cantidad = 0;
    double precioUnitario = 0.0;

    Articulo() = default;
    Articulo(const string& nom, int cant, double precio)
        : nombre(nom), cantidad(cant), precioUnitario(precio) {}

    double valorTotal() const { return cantidad * precioUnitario; }
};

// ======= Ejercicio 6: Fracción =======
struct Fraccion {
    int numerador = 0;
    int denominador = 1;

    Fraccion() = default;
    Fraccion(int num, int denom) : numerador(num), denominador(denom == 0 ? 1 : denom) {}

    // Euclides para máximo común divisor
    static int mcd(int a, int b) {
        a = abs(a); b = abs(b);
        while (b != 0) {
            int t = a % b;
            a = b;
            b = t;
        }
        return a == 0 ? 1 : a;
    }

    void simplificar() {
        int d = mcd(numerador, denominador);
        numerador /= d;
        denominador /= d;
        if (denominador < 0) { // mantener denominador positivo
            denominador = -denominador;
            numerador = -numerador;
        }
    }
};

// ======= Ejercicio 7: Gestión de contactos =======
struct Contacto {
    string nombre;
    string telefono;
    string email;

    Contacto() = default;
    Contacto(const string& n, const string& t, const string& e) : nombre(n), telefono(t), email(e) {}
};

// ======= Funciones de impresión =======
void mostrarProducto(const Producto& p) {
    cout << fixed << setprecision(2)
         << "Producto: " << p.nombre
         << ", Precio: $" << p.precio
         << ", Stock: " << p.stock << '\n';
}

void mostrarProductoMod(const Producto_modificado& p) {
    cout << fixed << setprecision(2)
         << "Producto: " << p.nombre
         << ", Precio: $" << p.precio
         << ", Stock: " << p.stock
         << ", Disponible: " << (p.disponible() ? "Sí" : "No")
         << ", Válido: " << (p.esValido() ? "Sí" : "No") << '\n';
}

void mostrarPolinomio(const Polinomio& poly) {
    cout << "Polinomio: ";
    if (poly.coeficientes.empty()) {
        cout << "0\n";
        return;
    }
    for (size_t i = 0; i < poly.coeficientes.size(); ++i) {
        double c = poly.coeficientes[i];
        if (i > 0 && c >= 0) cout << '+';
        cout << c;
        if (i > 0) cout << "x^" << i << ' ';
    }
    cout << '\n';
}

void mostrarArticulo(const Articulo& a) {
    cout << fixed << setprecision(2)
         << "Artículo: " << a.nombre
         << ", Cantidad: " << a.cantidad
         << ", Precio Unitario: $" << a.precioUnitario
         << ", Valor Total: $" << a.valorTotal() << '\n';
}

void mostrarFraccion(const Fraccion& f) {
    cout << "Fracción: " << f.numerador << "/" << f.denominador << '\n';
}

void mostrarContacto(const Contacto& c) {
    cout << "Contacto: " << c.nombre
         << ", Teléfono: " << c.telefono
         << ", Email: " << c.email << '\n';
}

// ======= Main: demostraciones =======
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Parte 1: creación de Productos con varias formas
    cout << "=== 1. Producto con constructores e inicializadores ===\n";
    Producto p1("Manzana", 0.5, 100);
    Producto p2("Banana", 0.3);        // stock por defecto = 0
    Producto p3("Cereza");             // precio y stock por defecto
    mostrarProducto(p1);
    mostrarProducto(p2);
    mostrarProducto(p3);

    cout << '\n';

    // Parte 2: Métodos const y validación, filtrar no válidos
    cout << "=== 2. Métodos const y validación ===\n";
    vector<Producto_modificado> listaMod = {
        {"Manzana", 0.5, 100},
        {"Banana", -0.3, 50}, // precio negativo -> no válido
        {"Cereza", 0.2, 0},   // válido pero no disponible
        {"", 1.0, 10}         // nombre vacío -> no válido
    };

    cout << "Antes de filtrar:\n";
    for (const auto& pm : listaMod) mostrarProductoMod(pm);

    // eliminar los no válidos (esValido() == false)
    listaMod.erase(remove_if(listaMod.begin(), listaMod.end(),
                             [](const Producto_modificado& p){ return !p.esValido(); }),
                   listaMod.end());

    cout << "\nDespués de filtrar (solo válidos):\n";
    for (const auto& pm : listaMod) mostrarProductoMod(pm);

    cout << '\n';

    // Parte 3: operadores == y <, ordenar y buscar
    cout << "=== 3. Operadores == y < para ordenar y buscar ===\n";
    vector<Producto> inventario = {
        {"Manzana", 0.5, 100}, {"Banana", 0.3, 50}, {"Cereza", 0.2, 0},
        {"Durazno", 0.5, 30}, {"Pera", 0.4, 20}, {"Uva", 0.6, 80},
        {"Mango", 1.0, 15}, {"Kiwi", 1.2, 25}, {"Fresa", 0.8, 60},
        {"Sandía", 3.0, 10}, {"Melón", 2.5, 5}, {"Piña", 1.5, 12}
    };

    // ordenar usando operator<
    sort(inventario.begin(), inventario.end());
    cout << "Inventario ordenado (por precio ascendente, luego nombre):\n";
    for (const auto& pr : inventario) mostrarProducto(pr);

    // búsqueda por igualdad de nombre (ignora mayúsculas)
    string busqueda = "mango";
    auto it = find_if(inventario.begin(), inventario.end(),
                      [&busqueda](const Producto& p) {
                          return toMinusculas(p.nombre) == toMinusculas(busqueda);
                      });
    cout << '\n';
    cout << "Búsqueda del producto \"" << busqueda << "\":\n";
    if (it != inventario.end()) {
        cout << "Producto buscado encontrado: ";
        mostrarProducto(*it);
    } else {
        cout << "Producto buscado no encontrado.\n";
    }

    cout << '\n';

    // Parte 4: Polinomio
    cout << "=== 4. Polinomio ===\n";
    Polinomio poly({2.0, -3.0, 0.5}); // 2 - 3x + 0.5x^2
    mostrarPolinomio(poly);
    cout << "Evaluar en x=2 -> " << fixed << setprecision(4) << poly.evaluar(2.0) << '\n';

    cout << '\n';

    // Parte 5: Inventario complejo (Artículo)
    cout << "=== 5. Inventario más complejo ===\n";
    Articulo articulo("Laptop", 10, 799.99);
    mostrarArticulo(articulo);

    cout << '\n';

    // Parte 6: Fracción
    cout << "=== 6. Fracción ===\n";
    Fraccion f(6, -8);
    cout << "Antes de simplificar: ";
    mostrarFraccion(f);
    f.simplificar();
    cout << "Después de simplificar: ";
    mostrarFraccion(f);

    cout << '\n';

    // Parte 7: Gestión de contactos
    cout << "=== 7. Gestión de contactos ===\n";
    vector<Contacto> agenda = {
        Contacto("Juan Pérez", "123456789", "juan.perez@example.com"),
        Contacto("María López", "987654321", "maria.lopez@example.com")
    };
    for (const auto& c : agenda) mostrarContacto(c);

    return 0;
}