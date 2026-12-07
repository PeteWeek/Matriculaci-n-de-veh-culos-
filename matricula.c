#include <stdio.h>
#include <string.h>
#include "matricula.h"

int cargarUsuarioArchivo(Usuario usuarios[], int*total){

    FILE *archivo = fopen("usuarios.txt","r");
	if (archivo == NULL ){
		return 0;
    }
    *total = 0;
    while (*total < MAX_USUARIOS && fscanf(archivo, "%s %s %d", usuarios[*total].nombre, usuarios[*total].clave, &usuarios[*total].rol) == 3) {
		(*total)++;
    } 
    fclose(archivo);
    return 1;
}

int iniciarSesion(Usuario usuarios[], int total, int *rolActivo, char usuarioActivo[]) {
	char nombreIngresado[20];
	char claveIngresada[20];
		
	printf("\n--- INICIO DE SESION ---\n");
	printf("Usuario: ");
	fgets(nombreIngresado, sizeof(nombreIngresado), stdin);
	nombreIngresado[strcspn(nombreIngresado, "\n")] = '\0';
		
	printf("Clave: ");
	fgets(claveIngresada, sizeof(claveIngresada), stdin);
	claveIngresada[strcspn(claveIngresada, "\n")] = '\0';
		
	// Validar que ninguno tenga espacios en blanco ni esté vacío
	if (strchr(nombreIngresado, ' ') != NULL || strchr(claveIngresada, ' ') != NULL ||
		strlen(nombreIngresado) == 0 || strlen(claveIngresada) == 0) {
		printf("Error: No se permiten espacios en blanco ni campos vacios.\n");
		return 0;
	}
		
	for (int i = 0; i < total; i++) {
		if (strcmp (usuarios[i].nombre, nombreIngresado) == 0 && strcmp(usuarios[i].clave, claveIngresada) == 0) {
			*rolActivo = usuarios[i].rol;
			strcpy(usuarioActivo, usuarios[i].nombre);
			return 1;
		}
	}
	return 0;
}




void menuAdministrador(Vehiculo vehiculos[], int *contadorVehiculos, Usuario usuarios[], int *contadorUsuarios) {
	int opcion = 0;
	
	do {
		printf("\n=== MENU ADMINISTRADOR ===\n");
		printf("1. Registrar nuevo usuario (Operador / Propietario / Administrador)\n");
		printf("2. Ver reporte global de recaudacion\n");
		printf("3. Listar todos los vehiculos \n"); //(Pendiente integrar modulo vehiculos)
		printf("4. Cerrar sesion y salir\n");
		printf("Seleccione una opcion: ");
		
		if (scanf("%d", &opcion) != 1) {
			opcion = 0; // Fuerza opcion invalida si escriben texto
		}
		while (getchar() != '\n'); // Limpia el buffer de teclado
		
		switch (opcion) {
		case 1:
			registrarUsuario(usuarios, contadorUsuarios);
			break;
		case 2:
			reporteRecaudacionGlobal(vehiculos, *contadorVehiculos);
			break;
		case 3:
			printf("Total de vehiculos en memoria actualmente: %d\n", *contadorVehiculos);
			break;
		case 4:
			printf("Cerrando sesion de Administrador...\n");
			break;
		default:
			printf("Opcion invalida. Intente nuevamente.\n");
		}
	} while (opcion != 4);
}




void menuOperador(Vehiculo vehiculos[], int *contadorVehiculos) {
	printf("\n=== MENU OPERADOR DE VENTANILLA ===\n");
}



void menuPropietario(Vehiculo vehiculos[], int contadorVehiculos, char cedulaPropietario[]) {
	printf("\n=== MENU PROPIETARIO - CEDULA: %s ===\n", cedulaPropietario);
}





void registrarUsuario (Usuario usuarios[], int *total){
	if (*total >= MAX_USUARIOS){
		printf ("Error: no se puede registrar mas usuarios\n");
		return;
	} 
	
	Usuario nuevo;
	printf ("\n --- REGISTRO NUEVO USUARIO --- \n");
	printf ("Nombre del usuario (En caso de ser propietario registrar su cedula): ");
	fgets (nuevo.nombre, sizeof (nuevo.nombre), stdin);
	nuevo.nombre[strcspn(nuevo.nombre, "\n")] = '\0';
	
	printf ("\n --- REGISTRO NUEVO USUARIO --- \n");
	
	if (strchr(nuevo.nombre, ' ') != NULL || strlen(nuevo.nombre) == 0) {
		printf("Error: El usuario no puede estar vacio ni contener espacios.\n");
		return;
	}
	
	
	// Verificar que no exista un usuario con el mismo nombre
	for (int i = 0; i < *total; i++) {
		if (strcmp(usuarios[i].nombre, nuevo.nombre) == 0) {
			printf("Error: Este usuario ya se encuentra registrado.\n");
			return;
		}
	}
	
	printf("Clave: ");
	fgets(nuevo.clave, sizeof(nuevo.clave), stdin);
	nuevo.clave[strcspn(nuevo.clave, "\n")] = '\0';
	
	if (strchr(nuevo.clave, ' ') != NULL || strlen(nuevo.clave) == 0) {
		printf("Error: La clave no puede estar vacia ni contener espacios en blanco.\n");
		return;
	}
	
	printf("Roles para el usuario a registrar: (1: Administrador | 2: Operador | 3: Propietario): ");
	if (scanf("%d", &nuevo.rol) != 1 || nuevo.rol < 1 || nuevo.rol > 3) {
		while (getchar() != '\n'); // Limpiar basura si ingresaron letras
		printf("Error: Rol invalido. El rol debe ser 1, 2 o 3.\n");
		return;
	}
	while (getchar() != '\n'); // Limpiar el Enter que deja scanf
	
	// Guardar en el arreglo en memoria
	usuarios[*total] = nuevo;
	(*total)++;
	
	// Guardar permanentemente en usuarios.txt
	FILE *archivo = fopen("usuarios.txt", "a");
	if (archivo != NULL) {
		fprintf(archivo, "\n%s %s %d", nuevo.nombre, nuevo.clave, nuevo.rol);
		fclose(archivo);
		printf("Usuario '%s' registrado y guardado con exito.\n", nuevo.nombre);
	} else {
		printf("Usuario agregado en memoria, pero no se pudo actualizar usuarios.txt.\n");
	}
}
	
	
void reporteRecaudacionGlobal(Vehiculo vehiculos[], int cont) {
	int totalMatriculados = 0;
	float sumaSubtotales = 0, sumaRecargos = 0, sumaDescuentos = 0, sumaMultas = 0, totalRecaudado = 0;
		
	for (int i = 0; i < cont; i++) {
		if (vehiculos[i].matriculado == 1) {
			totalMatriculados++;
			sumaSubtotales += vehiculos[i].subtotal;
			sumaRecargos += vehiculos[i].recargos;
			sumaDescuentos += vehiculos[i].descuentos;
			sumaMultas += vehiculos[i].multas;
			totalRecaudado += vehiculos[i].totalPagar;
		}
	}
	
	printf("\n=== REPORTE GLOBAL DE RECAUDACION ===\n");
	printf("Vehiculos registrados en sistema : %d\n", cont);
	printf("Vehiculos matriculados (pagados) : %d\n", totalMatriculados);
	printf("---------------------------------------\n");
	printf("Total tasas base                 :  $%.2f\n", sumaSubtotales);
	printf("Total recargos                   :  $%.2f\n", sumaRecargos);
	printf("Total descuentos aplicados       : -$%.2f\n", sumaDescuentos);
	printf("Total multas cobradas            :  $%.2f\n", sumaMultas);
	printf("---------------------------------------\n");
	printf("RECAUDACION TOTAL NETA           : $%.2f\n", totalRecaudado);
}
	


	
	
	
	
