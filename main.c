#include <stdio.h>
#include "funciones.h"

int main() {
    inicializarInventario();

    int op;
    do {
        int nA = contarRegistros("autos.bin", sizeof(Vehiculo));
        int nC = contarRegistros("clientes.bin", sizeof(Cliente));
        int nV = contarRegistros("ventas.bin", sizeof(Venta));

        printf("\n--- RUEDAS DE ORO: PANEL DE CONTROL ---\n");
        printf("1. Registrar Cliente\n");
        printf("2. Ver Clientes Registrados\n");
        printf("3. Ver Inventario Completo\n");
        printf("4. Agregar Vehiculo\n");

        if (nA > 0) {
            printf("5. Buscar por Preferencias (Caso Ruben)\n");
            printf("6. Eliminar Vehiculo\n");
        }
        if (nA > 0 && nC > 0) {
            printf("7. REALIZAR VENTA\n");
        }
        if (nV > 0) {
            printf("8. Ver Resumen Detallado de Ventas\n");
        }
        
        printf("0. Salir\n");
        printf("Escoja una opcion: ");
        op = leerEnteroRango(0, 8);

        switch(op) {
            case 1: registrarCliente(); break;
            case 2: listarClientes(); break;
            case 3: mostrarTodoInventario(); break;
            case 4: agregarVehiculo(); break;
            case 5: if(nA > 0) buscarFlexible(); break;
            case 6: if(nA > 0) eliminarVehiculo(); break;
            case 7: if(nA > 0 && nC > 0) realizarVenta(); break;
            case 8: if(nV > 0) verReporteVentasDetallado(); break;
        }
    } while (op != 0);

    return 0;
}