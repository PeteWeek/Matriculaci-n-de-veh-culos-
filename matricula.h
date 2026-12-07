#ifndef MATRICULA_H
#define MATRICULA_H

#define MAX_USUARIOS 20
#define MAX_VEHICULOS 100
#define TASA_BASE 0.015
#define MULTA_REVISION 25.00

typedef struct {
	char nombre [20];
	char clave [20];
	int rol;
} Usuario;

typedef struct {
	char placa [10];
	char cedula [11];
	int anio;
	int tipo;
	float avaluo;
	int revisiones [3];
	float subtotal;
	float recargos;
	float descuentos;
	float multas;
	float totalPagar;
	int matriculado;
} Vehiculo;

int cargarUsuarioArchivo(Usuario usuarios[], int*total);

int iniciarSesion(Usuario usuarios[], int total, int *rolActivo, char usuarioActivo[]);
void menuAdministrador(Vehiculo vehiculos[], int *contadorVehiculos, Usuario usuarios[], int *contadorUsuarios);
void menuOperador(Vehiculo vehiculos[], int*contadorVehiculos);
void menuPropietario (Vehiculo vehiculos[], int contadorVehiculos, char cedulaPropietario[]);

void registrarUsuario (Usuario usuarios[], int *total);
void reporteRecaudacionGlobal (Vehiculo vehiculos[], int contador);



#endif
