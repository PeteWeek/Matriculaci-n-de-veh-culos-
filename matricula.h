#ifndef MATRICULA_H
#define MATRICULA_H

/* Constantes de capacidad y longitudes */
#define MAX_VEHICULOS 100
#define MAX_USUARIOS 50
#define TAM_PLACA 10
#define TAM_CEDULA 11
#define TAM_USER 20
#define TAM_PASS 20
#define NUM_REVISIONES 3

/* Constantes de reglas de negocio (Anio base: 2026) */
#define ANIO_ACTUAL 2026
#define TASA_BASE_PORCENTAJE 0.015f
#define RECARGO_COMERCIAL 0.15f
#define DESCUENTO_MOTO 0.20f
#define RECARGO_ANTIGUEDAD 0.10f
#define LIMITE_ANTIGUEDAD 10
#define TOPE_AVALUO_DESCUENTO 15000.0f
#define PORCENTAJE_DESCUENTO 0.10f
#define MULTA_POR_REVISION 25.0f

/* Estructura de Usuario */
typedef struct {
	char username[TAM_USER];
	char password[TAM_PASS];
	int rol; /* 1: Administrador, 2: Operador, 3: Propietario */
} Usuario;

/* Estructura de Vehiculo */
typedef struct {
	char placa[TAM_PLACA];
	char cedula[TAM_CEDULA];
	int anio;
	int tipo; /* 1: Particular, 2: Comercial, 3: Moto */
	float avaluo;
	int revisiones[NUM_REVISIONES]; /* 1: Aprobada, 0: Reprobada */
	float subtotal;
	float recargos;
	float descuentos;
	float multas;
	float totalPagar;
	int matriculado; /* 0: Pendiente/Bloqueado, 1: Matriculado */
} Vehiculo;

/* Prototipos de gestion de vehiculos (Rol 2 y Rol 3) */
void registrarVehiculo(Vehiculo v[], int *cont);
void registrarRevisiones(Vehiculo *veh);
float calcularMatricula(Vehiculo *veh);

#endif

