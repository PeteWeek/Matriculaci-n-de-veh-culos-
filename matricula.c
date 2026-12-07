#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "matricula.h"

/* Limpia caracteres residuales en el bufer de entrada */
static void limpiarBufer(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
	}
}

/* Verifica que la cedula tenga exactamente 10 digitos numericos */
static int validarCedula(const char cedula[]) {
	int i;
	if (strlen(cedula) != 10) {
		return 0;
	}
	for (i = 0; i < 10; i++) {
		if (!isdigit((unsigned char)cedula[i])) {
			return 0;
		}
	}
	return 1;
}

/* Verifica si la placa ya existe en el arreglo de vehiculos */
static int existePlaca(Vehiculo v[], int cont, const char placa[]) {
	int i;
	for (i = 0; i < cont; i++) {
		if (strcmp(v[i].placa, placa) == 0) {
			return 1;
		}
	}
	return 0;
}

/* Convierte una cadena a mayusculas para normalizar placas */
static void aMayusculas(char cad[]) {
	int i;
	for (i = 0; cad[i] != '\0'; i++) {
		cad[i] = (char)toupper((unsigned char)cad[i]);
	}
}

/* 1. Registra un nuevo vehiculo validando datos, cedula y placa unica */
void registrarVehiculo(Vehiculo v[], int *cont) {
	Vehiculo nuevo;
	int entradaValida;
	int i;
	
	if (*cont >= MAX_VEHICULOS) {
		printf("No se pueden registrar mas vehiculos (limite alcanzado).\n");
		return;
	}
	
	/* Placa no vacia y no repetida */
	do {
		printf("Ingrese la placa: ");
		if (scanf("%9s", nuevo.placa) != 1) {
			limpiarBufer();
			entradaValida = 0;
			continue;
		}
		limpiarBufer();
		aMayusculas(nuevo.placa);
		
		if (strlen(nuevo.placa) == 0) {
			printf("La placa no puede estar vacia.\n");
			entradaValida = 0;
		} else if (existePlaca(v, *cont, nuevo.placa)) {
			printf("Error: la placa ya esta registrada.\n");
			entradaValida = 0;
		} else {
			entradaValida = 1;
		}
	} while (!entradaValida);
	
	/* Cedula de 10 digitos */
	do {
		printf("Ingrese la cedula del propietario (10 digitos): ");
		if (scanf("%10s", nuevo.cedula) != 1) {
			limpiarBufer();
			entradaValida = 0;
			continue;
		}
		limpiarBufer();
		
		if (!validarCedula(nuevo.cedula)) {
			printf("Error: la cedula debe tener exactamente 10 digitos numericos.\n");
			entradaValida = 0;
		} else {
			entradaValida = 1;
		}
	} while (!entradaValida);
	
	/* Anio de fabricacion positivo y coherente */
	do {
		printf("Ingrese el anio de fabricacion: ");
		if (scanf("%d", &nuevo.anio) != 1) {
			limpiarBufer();
			printf("Error: ingrese un anio numerico valido.\n");
			entradaValida = 0;
		} else if (nuevo.anio <= 0 || nuevo.anio > ANIO_ACTUAL) {
			limpiarBufer();
			printf("Error: el anio debe ser positivo y no mayor a %d.\n", ANIO_ACTUAL);
			entradaValida = 0;
		} else {
			limpiarBufer();
			entradaValida = 1;
		}
	} while (!entradaValida);
	
	/* Tipo de vehiculo: 1 Particular, 2 Comercial, 3 Moto */
	do {
		printf("Ingrese el tipo (1: Particular, 2: Comercial, 3: Moto): ");
		if (scanf("%d", &nuevo.tipo) != 1) {
			limpiarBufer();
			printf("Error: ingrese una opcion numerica (1, 2 o 3).\n");
			entradaValida = 0;
		} else if (nuevo.tipo < 1 || nuevo.tipo > 3) {
			limpiarBufer();
			printf("Error: tipo invalido. Seleccione 1, 2 o 3.\n");
			entradaValida = 0;
		} else {
			limpiarBufer();
			entradaValida = 1;
		}
	} while (!entradaValida);
	
	/* Avaluo comercial positivo */
	do {
		printf("Ingrese el avaluo comercial: ");
		if (scanf("%f", &nuevo.avaluo) != 1) {
			limpiarBufer();
			printf("Error: ingrese un valor numerico valido.\n");
			entradaValida = 0;
		} else if (nuevo.avaluo <= 0.0f) {
			limpiarBufer();
			printf("Error: el avaluo debe ser mayor que 0.\n");
			entradaValida = 0;
		} else {
			limpiarBufer();
			entradaValida = 1;
		}
	} while (!entradaValida);
	
	/* Inicializacion de revisiones, valores y estado pendiente (0) */
	for (i = 0; i < NUM_REVISIONES; i++) {
		nuevo.revisiones[i] = 0;
	}
	nuevo.subtotal = 0.0f;
	nuevo.recargos = 0.0f;
	nuevo.descuentos = 0.0f;
	nuevo.multas = 0.0f;
	nuevo.totalPagar = 0.0f;
	nuevo.matriculado = 0;
	
	v[*cont] = nuevo;
	(*cont)++;
	
	printf("Vehiculo registrado correctamente.\n");
}

/* 2. Registra las 3 revisiones tecnicas anuales (1: Aprobada, 0: Reprobada) */
void registrarRevisiones(Vehiculo *veh) {
	int i, valor, valido;
	
	if (veh == NULL) {
		return;
	}
	
	for (i = 0; i < NUM_REVISIONES; i++) {
		do {
			printf("Revision anual %d (1: Aprobada, 0: Reprobada): ", i + 1);
			if (scanf("%d", &valor) != 1) {
				limpiarBufer();
				printf("Error: ingrese 1 o 0.\n");
				valido = 0;
			} else if (valor != 0 && valor != 1) {
				limpiarBufer();
				printf("Error: solo se permite 1 (Aprobada) o 0 (Reprobada).\n");
				valido = 0;
			} else {
				limpiarBufer();
				valido = 1;
			}
		} while (!valido);
		
		veh->revisiones[i] = valor;
	}
	
	printf("Revisiones tecnicas registradas.\n");
}

/* 3. Calcula el valor de matricula segun reglas de negocio (anio base 2026) */
float calcularMatricula(Vehiculo *veh) {
	int i;
	int aprobadas = 0;
	int reprobadas = 0;
	int antiguedad;
	float tasaBase;
	float ajusteTipo = 0.0f;
	float recargoAntiguedad = 0.0f;
	
	if (veh == NULL) {
		return 0.0f;
	}
	
	for (i = 0; i < NUM_REVISIONES; i++) {
		if (veh->revisiones[i] == 1) {
			aprobadas++;
		}
	}
	reprobadas = NUM_REVISIONES - aprobadas;
	
	/* Si tiene 0 revisiones aprobadas, se bloquea la matricula */
	if (aprobadas == 0) {
		veh->subtotal = 0.0f;
		veh->recargos = 0.0f;
		veh->descuentos = 0.0f;
		veh->multas = reprobadas * MULTA_POR_REVISION;
		veh->totalPagar = 0.0f;
		veh->matriculado = 0;
		printf("Matricula bloqueada: el vehiculo tiene 0 revisiones aprobadas.\n");
		return 0.0f;
	}
	
	/* Tasa base: 1.5% del avaluo */
	tasaBase = veh->avaluo * TASA_BASE_PORCENTAJE;
	
	/* Ajuste por tipo sobre la tasa base */
	if (veh->tipo == 2) {
		ajusteTipo = tasaBase * RECARGO_COMERCIAL;
	} else if (veh->tipo == 3) {
		ajusteTipo = -(tasaBase * DESCUENTO_MOTO);
	}
	
	/* Recargo por antiguedad: +10% sobre tasa base si > 10 anios (respecto a 2026) */
	antiguedad = ANIO_ACTUAL - veh->anio;
	if (antiguedad > LIMITE_ANTIGUEDAD) {
		recargoAntiguedad = tasaBase * RECARGO_ANTIGUEDAD;
	}
	
	/* Subtotal antes de descuentos y multas */
	veh->subtotal = tasaBase + ajusteTipo;
	veh->recargos = recargoAntiguedad;
	
	/* Descuento: -10% sobre el subtotal si avaluo < $15,000 y 3 revisiones aprobadas */
	if (veh->avaluo < TOPE_AVALUO_DESCUENTO && aprobadas == NUM_REVISIONES) {
		veh->descuentos = veh->subtotal * PORCENTAJE_DESCUENTO;
	} else {
		veh->descuentos = 0.0f;
	}
	
	/* Multas: $25.00 por cada revision reprobada */
	veh->multas = reprobadas * MULTA_POR_REVISION;
	
	/* Total a pagar */
	veh->totalPagar = veh->subtotal + veh->recargos - veh->descuentos + veh->multas;
	if (veh->totalPagar < 0.0f) {
		veh->totalPagar = 0.0f;
	}
	
	veh->matriculado = 1;
	return veh->totalPagar;
}
