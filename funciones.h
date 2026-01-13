#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_STR 50

typedef struct {
    int id;
    char marca[MAX_STR];
    char modelo[MAX_STR];
    int anio;
    float precio;
    char estado[MAX_STR]; 
    int activo; 
} Vehiculo;

typedef struct {
    int id;
    char nombre[MAX_STR];
    int edad;
} Cliente;

typedef struct {
    int idVenta;
    int idVehiculo;
    int idCliente;
    float total;
} Venta;

// Lógica de Archivos y Gestión
void inicializarInventario();
void mostrarTodoInventario();
void registrarCliente();
void listarClientes();
void agregarVehiculo();
void eliminarVehiculo();
void buscarFlexible();
void realizarVenta();
void verReporteVentasDetallado();

// Validaciones Blindadas
void limpiarBuffer();
int leerEnteroPositivo();
int leerEnteroRango(int min, int max);
float leerFloatPositivo();
void leerSoloLetras(char *destino);
int contarRegistros(const char *archivo, int tam);

#endif