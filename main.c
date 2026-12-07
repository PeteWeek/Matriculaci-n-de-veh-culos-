#include <stdio.h>
#include "matricula.h"

static void limpiarBuferMain(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
	}
}

int main(void) {
	Vehiculo vehiculos[MAX_VEHICULOS];
	int totalVehiculos = 0;
	int opcion = -1;
	int indice;
	float total;
	
	do {
		printf("\n--- PRUEBA GESTION VEHICULAR (ROL 2) ---\n");
		printf("1. Registrar vehiculo\n");
		printf("2. Registrar 3 revisiones tecnicas\n");
		printf("3. Calcular matricula\n");
		printf("0. Salir\n");
		printf("Seleccione una opcion: ");
		
		if (scanf("%d", &opcion) != 1) {
			limpiarBuferMain();
			printf("Entrada invalida.\n");
			opcion = -1;
			continue;
		}
		limpiarBuferMain();
		
		switch (opcion) {
		case 1:
			registrarVehiculo(vehiculos, &totalVehiculos);
			break;
			
		case 2:
			if (totalVehiculos == 0) {
				printf("Primero registre al menos un vehiculo.\n");
			} else {
				printf("Indice del vehiculo (0 a %d): ", totalVehiculos - 1);
				if (scanf("%d", &indice) == 1 && indice >= 0 && indice < totalVehiculos) {
					limpiarBuferMain();
					registrarRevisiones(&vehiculos[indice]);
				} else {
					limpiarBuferMain();
					printf("Indice fuera de rango.\n");
				}
			}
			break;
			
		case 3:
			if (totalVehiculos == 0) {
				printf("Primero registre al menos un vehiculo.\n");
			} else {
				printf("Indice del vehiculo (0 a %d): ", totalVehiculos - 1);
				if (scanf("%d", &indice) == 1 && indice >= 0 && indice < totalVehiculos) {
					limpiarBuferMain();
					total = calcularMatricula(&vehiculos[indice]);
					printf("Subtotal: %.2f | Recargos: %.2f | Descuentos: %.2f | Multas: %.2f | Total: %.2f\n",
						   vehiculos[indice].subtotal,
						   vehiculos[indice].recargos,
						   vehiculos[indice].descuentos,
						   vehiculos[indice].multas,
						   total);
				} else {
					limpiarBuferMain();
					printf("Indice fuera de rango.\n");
				}
			}
			break;
			
		case 0:
			printf("Saliendo de la prueba...\n");
			break;
			
		default:
			printf("Opcion no valida.\n");
			break;
		}
	} while (opcion != 0);
	
	return 0;
}
