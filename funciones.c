#include <stdio.h>
#include <string.h>
#include "funciones.h"

const char *F_AUTO = "autos.bin";
const char *F_CLIENTE = "clientes.bin";
const char *F_VENTA = "ventas.bin";

// --- VALIDACIONES ---
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int leerEnteroPositivo() {
    int n;
    while (scanf("%d", &n) != 1 || n < 0) {
        printf("Error: Ingrese un numero entero positivo: ");
        limpiarBuffer();
    }
    limpiarBuffer();
    return n;
}

int leerEnteroRango(int min, int max) {
    int n;
    while (scanf("%d", &n) != 1 || n < min || n > max) {
        printf("Opcion invalida (%d-%d): ", min, max);
        limpiarBuffer();
    }
    limpiarBuffer();
    return n;
}

float leerFloatPositivo() {
    float n;
    while (scanf("%f", &n) != 1 || n <= 0) {
        printf("Error: Ingrese un precio valido (>0): ");
        limpiarBuffer();
    }
    limpiarBuffer();
    return n;
}

void leerSoloLetras(char *destino) {
    int valido;
    do {
        valido = 1;
        scanf(" %[^\n]s", destino);
        limpiarBuffer();
        for (int i = 0; destino[i] != '\0'; i++) {
            if (!((destino[i] >= 'a' && destino[i] <= 'z') || (destino[i] >= 'A' && destino[i] <= 'Z') || destino[i] == ' ')) {
                printf("Error: Solo se permiten letras. Reintente: ");
                valido = 0; break;
            }
        }
    } while (!valido);
}

// --- INICIALIZACIÓN ---
void inicializarInventario() {
    FILE *f = fopen(F_AUTO, "rb");
    if (!f) {
        f = fopen(F_AUTO, "wb");
        Vehiculo iniciales[5] = {
            {1, "Chevrolet", "Silverado", 2022, 35000.0, "Usado", 1},
            {2, "Chevrolet", "D-Max", 2015, 13500.0, "Usado", 1},
            {3, "Toyota", "Hilux", 2024, 48000.0, "Nuevo", 1},
            {4, "Mazda", "CX-3", 2025, 24500.0, "Nuevo", 1},
            {5, "Ford", "F-150", 2018, 29000.0, "Usado", 1}
        };
        fwrite(iniciales, sizeof(Vehiculo), 5, f);
    }
    if (f) fclose(f);
}

// --- GESTIÓN DE CLIENTES ---
void registrarCliente() {
    FILE *f = fopen(F_CLIENTE, "ab");
    Cliente c;
    printf("\nID unico Cliente: "); c.id = leerEnteroPositivo();
    printf("Nombre: "); leerSoloLetras(c.nombre);
    printf("Edad: "); c.edad = leerEnteroRango(18, 100);
    fwrite(&c, sizeof(Cliente), 1, f);
    fclose(f);
}

void listarClientes() {
    FILE *f = fopen(F_CLIENTE, "rb");
    if(!f) return;
    Cliente c;
    printf("\n--- CLIENTES REGISTRADOS ---\n");
    printf("%-5s %-20s %-5s\n", "ID", "Nombre", "Edad");
    while(fread(&c, sizeof(Cliente), 1, f)) printf("%-5d %-20s %-5d\n", c.id, c.nombre, c.edad);
    fclose(f);
}

// --- GESTIÓN DE VEHÍCULOS ---
void mostrarTodoInventario() {
    FILE *f = fopen(F_AUTO, "rb");
    if(!f) return;
    Vehiculo v;
    printf("\n--- INVENTARIO COMPLETO ---\n");
    printf("%-4s %-12s %-10s %-5s %-9s %-8s\n", "ID", "Marca", "Modelo", "Anio", "Precio", "Estado");
    while(fread(&v, sizeof(Vehiculo), 1, f)) {
        if(v.activo) printf("%-4d %-12s %-10s %-5d %-9.2f %-8s\n", v.id, v.marca, v.modelo, v.anio, v.precio, v.estado);
    }
    fclose(f);
}

void buscarFlexible() {
    FILE *f = fopen(F_AUTO, "rb");
    if(!f) return;
    char m[MAX_STR]; float p;
    printf("\nMarca a buscar (0 para todas): "); scanf("%s", m); limpiarBuffer();
    printf("Presupuesto maximo (0 para omitir): "); p = leerFloatPositivo();
    Vehiculo v;
    printf("\n--- RESULTADOS ---\n");
    while(fread(&v, sizeof(Vehiculo), 1, f)) {
        if(v.activo && (strcmp(m,"0")==0 || strcmp(v.marca,m)==0) && (p<=0 || v.precio<=p))
            printf("ID: %d | %s %s | $%.2f | %s\n", v.id, v.marca, v.modelo, v.precio, v.estado);
    }
    fclose(f);
}

void realizarVenta() {
    Venta ven; Vehiculo v; Cliente c;
    printf("\nID de Venta: "); ven.idVenta = leerEnteroPositivo();
    printf("ID del Cliente: "); int idC = leerEnteroPositivo();
    printf("ID del Vehiculo: "); int idV = leerEnteroPositivo();

    FILE *fA = fopen(F_AUTO, "rb+");
    int autoOk = 0;
    while(fread(&v, sizeof(Vehiculo), 1, fA)) {
        if(v.id == idV && v.activo) {
            ven.idCliente = idC; ven.idVehiculo = idV; ven.total = v.precio;
            v.activo = 0;
            fseek(fA, -(long)sizeof(Vehiculo), SEEK_CUR);
            fwrite(&v, sizeof(Vehiculo), 1, fA);
            autoOk = 1; break;
        }
    }
    fclose(fA);

    if(autoOk) {
        FILE *fV = fopen(F_VENTA, "ab");
        fwrite(&ven, sizeof(Venta), 1, fV);
        fclose(fV);
        printf("\n¡VENTA REALIZADA EXITOSAMENTE!\n");
    } else printf("\nError: Vehiculo no disponible.\n");
}

void verReporteVentasDetallado() {
    FILE *fV = fopen(F_VENTA, "rb");
    if(!fV) return;
    Venta ven; Vehiculo v; Cliente c;
    printf("\n--- REPORTE DETALLADO DE VENTAS ---\n");
    while(fread(&ven, sizeof(Venta), 1, fV)) {
        FILE *fA = fopen(F_AUTO, "rb");
        while(fread(&v, sizeof(Vehiculo), 1, fA)) if(v.id == ven.idVehiculo) break;
        fclose(fA);
        FILE *fC = fopen(F_CLIENTE, "rb");
        while(fread(&c, sizeof(Cliente), 1, fC)) if(c.id == ven.idCliente) break;
        fclose(fC);
        printf("Venta #%d | Cliente: %-12s | Auto: %-10s | Total: $%.2f\n", ven.idVenta, c.nombre, v.marca, ven.total);
    }
    fclose(fV);
}

int contarRegistros(const char *a, int s) { 
    FILE *f = fopen(a,"rb"); if(!f) return 0; 
    fseek(f,0,SEEK_END); long t = ftell(f); fclose(f); return (int)(t/s); 
}

void agregarVehiculo() {
    FILE *f = fopen(F_AUTO, "ab");
    Vehiculo v;
    printf("ID: "); v.id = leerEnteroPositivo();
    printf("Marca: "); leerSoloLetras(v.marca);
    printf("Modelo: "); scanf("%s", v.modelo); limpiarBuffer();
    printf("Anio: "); v.anio = leerEnteroRango(1950, 2026);
    printf("Precio: "); v.precio = leerFloatPositivo();
    printf("Estado (Nuevo/Usado): "); scanf("%s", v.estado); limpiarBuffer();
    v.activo = 1; fwrite(&v, sizeof(Vehiculo), 1, f); fclose(f);
}

void eliminarVehiculo() {
    int id; printf("ID a eliminar: "); id = leerEnteroPositivo();
    FILE *f = fopen(F_AUTO, "rb"); FILE *t = fopen("temp.bin", "wb");
    Vehiculo v;
    while(fread(&v, sizeof(Vehiculo), 1, f)) if(v.id != id) fwrite(&v, sizeof(Vehiculo), 1, t);
    fclose(f); fclose(t); remove(F_AUTO); rename("temp.bin", F_AUTO);
}