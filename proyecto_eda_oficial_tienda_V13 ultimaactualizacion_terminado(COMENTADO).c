#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>		// header para colores en pantalla

struct juegos {
	int id_juegos;
	float precio_juegos;
	char Nombre_juegos[50];
};

struct usuario {
	char Nombre_usuario[50];
	int Clave_usuario;
	float saldo;
};

struct usuario_aux {				// se declara un struct con una única variable para algoritmos de busqueda.
	char nombre_usuario_aux[50];
};

struct usuario_compra {
	int contrasena;
	char num_tarjeta[11];
	char correo[100];
	char telefono[14];
	float saldo;
};



void Loguin_usuario();
// Declaracion de funciones principales
void inicio_sesion (struct usuario*usuarios, struct usuario_aux* );
void Registro_usuario(struct usuario *);
void ayuda_usuario ();
// Declaracion de funciones internas.
void tienda_virtual( struct juegos*datos, struct usuario*usuarios, struct usuario_compra*, struct usuario_aux*);
void perfil_tienda(struct usuario*usuarios_tienda, struct usuario_aux*);
void juegos_tienda(struct juegos *);
void comprar_juegos(struct juegos *, struct usuario*, struct usuario_compra*);
void cargarsaldo(struct juegos *tienda, struct usuario* usuarios, struct usuario_compra*datos_compra );


int main() {

	Loguin_usuario();

	return 0;
}


void Loguin_usuario() {

	int opcion;
	struct usuario *personas = NULL;
	struct juegos*articulos = NULL;
	struct usuario_aux *auxiliar_Usuarios = NULL;
	struct usuario_compra*datos_compras = NULL;

	personas = (struct usuario*)malloc(sizeof(struct usuario));		// se reserva/libera memoria de tamaño (struct usuario*1) dentro de personas.
	if (personas == NULL) {											// ya que solo se va a cargar un dato en el struct a la vez.
		printf("error al asignar memoria\n");
		exit(0);
	}
	datos_compras = (struct usuario_compra*)malloc(sizeof(struct usuario_compra));
	if (datos_compras == NULL) {
		printf("error al asignar memoria\n");
		exit(0);
	}
	auxiliar_Usuarios = (struct usuario_aux*)malloc(sizeof(struct usuario_aux));
	if (auxiliar_Usuarios == NULL) {
		printf("error al asignar memoria en auxiliar usuarios...\n");
		exit(0);
	}
	articulos = (struct juegos*)malloc(sizeof(struct juegos));
	if (articulos == NULL) {
		printf("error al asignar memoria\n");
		exit(0);
	}

	do {
		printf("\033[0;33m");
		printf("--->>Seleccione una opcion<<---\n\n");
		printf("\033[0m");
		printf(" 1- Registrarse\n");
		printf(" 2- Inicia sesion\n");
		printf(" 3- Ayuda ySoporte\n");
		printf(" 0- Salir\n");
		scanf("%d", &opcion);

		switch (opcion) {

			case 1:

				inicio_sesion(personas, auxiliar_Usuarios);
				tienda_virtual(articulos, personas, datos_compras, auxiliar_Usuarios);

				break;
			case 2:
				Registro_usuario(personas);

				break;
			case 3:
				ayuda_usuario();
				break;
			case 0:
				printf(" \n");
				break;
			default:
				printf("opcion incorrecta\n");
				break;
		}

	} while (opcion != 0);
	free(personas);
	free(datos_compras);
	free(auxiliar_Usuarios);
	free(articulos);

}
void inicio_sesion (struct usuario*usuario_inicioSesion, struct usuario_aux*auxiliar_usuario_iniciosesion) {

	FILE*usuarios_cargados;
	char nombre_ingresado[50];
	int contrasena_usuario;
	int bandera = 0;
	int op_volver = 0;

	usuarios_cargados = fopen("usuarioscargados.txt", "rt");

	if (usuarios_cargados == NULL) {
		printf("error al abrir usuarioscargados.txt\n");
		exit(0);
	}
	do {
		printf("ingrese nombre de usuario \n");
		fflush(stdin);
		scanf("%s", nombre_ingresado);
		strcpy(auxiliar_usuario_iniciosesion->nombre_usuario_aux, nombre_ingresado); // se copia el usario para validar despues
		printf("ingrese contrasena\n");
		scanf("%d", &contrasena_usuario);
		rewind(usuarios_cargados);
		while (!feof(usuarios_cargados) && bandera != 1) {

			fscanf(usuarios_cargados, "%d|%f|%s\n", &usuario_inicioSesion->Clave_usuario, &usuario_inicioSesion->saldo, usuario_inicioSesion->Nombre_usuario);

			if (contrasena_usuario == usuario_inicioSesion->Clave_usuario && strcmp(usuario_inicioSesion->Nombre_usuario, nombre_ingresado) == 0) {
				strcpy(auxiliar_usuario_iniciosesion->nombre_usuario_aux, usuario_inicioSesion->Nombre_usuario);	// se copia nombre usuario solo si el usuario existe dentro del archivo, es decir es correcto.
				printf("\033[0;32m");
				printf("Ingreso exitoso\n");
				printf("\033[0m");

				bandera = 1;		// se utiliza la bandera como corte de control si es correcta la validacion.
			}

		}
		if (bandera != 1) {
			printf("\033[0;31m");
			printf("contrasena incorrecta , seguir intentando-[0] Volver -[1]  \n");
			printf("\033[0m");

			scanf("%d", &op_volver);
			if (op_volver == 1) {
				bandera = 1;
			}
			system("cls");

		}
	} while (bandera != 1);

	fclose(usuarios_cargados);

	system("cls");		// borrado logico
}

void Registro_usuario(struct usuario *usuario_Registro) {

	FILE*usuarios_cargados;
	char nombre_ingresado[50];
	int clave_ingresada;
	int bandera = 0;


	usuarios_cargados = fopen("usuarioscargados.txt", "rt");
	if (usuarios_cargados == NULL) {
		printf("error al abrir usuarioscargados.txt en registro usuario\n");
		exit(0);
	}
	system("cls");
	do {
		printf("\033[0;33m");
		printf("-->>CREA TU CUENTA<<--\n\n");
		printf("\033[0m");
		printf("ingrese nombre de usuario\n");
		fflush(stdin);
		scanf("%s", nombre_ingresado);
		printf("ingrese contrasena(numerica)\n");
		scanf("%d", &clave_ingresada);

		rewind(usuarios_cargados);
		while (!feof(usuarios_cargados) && bandera != 1) {
			fscanf(usuarios_cargados, "%d|%f|%s\n", &usuario_Registro->Clave_usuario, &usuario_Registro->saldo, usuario_Registro->Nombre_usuario);

			if (strcmp(usuario_Registro->Nombre_usuario, nombre_ingresado) == 0) {	// cada vez que se lee una linea del archivo, se compara con nombre usuario.
                printf("\033[0;31m");
				printf("\n nombre de usuario ya en uso""\n");
                printf("\033[0m");
				bandera = 1;
			}

		}
		fclose(usuarios_cargados);
		if (bandera != 1) {
             printf("\033[0;33m");
			printf("ingreso exitoso\n");
             printf("\033[0m");

			usuarios_cargados = fopen("usuarioscargados.txt", "at");

			if (usuarios_cargados == NULL) {
				printf("\n error al abrir el archivo en modo añadir...");
				exit(0);
			}
			usuario_Registro->saldo = 0;
			fprintf(usuarios_cargados,"%d|%f|%s\n", clave_ingresada, usuario_Registro->saldo, nombre_ingresado);	// si los datos son correctos se guarda en txt para validar en inicio_sesion.
			printf("\n datos guardados \n");
			fclose(usuarios_cargados);
			bandera = 1;

		}
	} while (bandera != 1);

}

void tienda_virtual( struct juegos*datos, struct usuario*usuarios, struct usuario_compra*datos_compras, struct usuario_aux* aux_usuario_tienda) {
	int opcion;
	int ingreso_ok = 0;
	FILE*usuarios_cargados;

	usuarios_cargados = fopen("usuarioscargados.txt", "rt");

	if (usuarios_cargados == NULL) {
		printf("\n error al abrir usuarios cargados en perfil");
		exit(0);
	}
	while (!feof(usuarios_cargados)) {

		fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios->Clave_usuario, &usuarios->saldo, usuarios->Nombre_usuario);
		if (strcmp(aux_usuario_tienda->nombre_usuario_aux, usuarios->Nombre_usuario) == 0) {		// se comprara nombre copiado enteriormente para una condicion de salida hacia menu principal.
			ingreso_ok = 1;
		}
	}
	fclose(usuarios_cargados);
	if (ingreso_ok != 1) {
		opcion = 0;
	} else {				// si el nombre fue encontrado en txt continua a tienda  de forma normal.

		do {
			printf("\033[0;33m");
			printf("\n\n---- TIENDA DE JUEGOS ----\n\n");
			printf("\033[0m");
			printf("1- Perfil\n");
			printf("2-explorar Juegos\n");
			printf("3-Comprar juego\n");
			printf("4-Cargar Saldo\n");
			printf("0- Cerrar Sesion\n");
			scanf("%d", &opcion);
			switch (opcion)

			{
				case 1:
					perfil_tienda(usuarios, aux_usuario_tienda);
					break;
				case 2:
					juegos_tienda(datos);
					break;
				case 3:
					comprar_juegos(datos, usuarios, datos_compras);
					break;
				case 4:
					cargarsaldo(datos, usuarios, datos_compras);
					break;
				case 0:
					break;
				default:
					printf("opcion incorrecta\n");
					break;
			}

		} while (opcion != 0);

	}

}

void perfil_tienda(struct usuario*usuarios_tienda, struct usuario_aux *usuario_aux_perfil) {
	FILE*usuarios_cargados;

	usuarios_cargados = fopen("usuarioscargados.txt", "rt");

	if (usuarios_cargados == NULL) {
		printf("\n error al abrir usuarios cargados en perfil");
		exit(0);
	}

	while (!feof(usuarios_cargados)) {
		fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios_tienda->Clave_usuario, &usuarios_tienda->saldo, usuarios_tienda->Nombre_usuario);
		// se utiliza valor leido en inicioSesion para busqueda e impresion de datos.

		if (strcmp(usuario_aux_perfil->nombre_usuario_aux, usuarios_tienda->Nombre_usuario) == 0) {
			system("cls");
			printf("\033[0;32m");
			printf("Usuario: %s \n", usuarios_tienda->Nombre_usuario);
			printf("\033[0;32m");
			printf("Saldo de usuario: %.2f\n", usuarios_tienda->saldo);
			printf("\033[0m");
		}
	}

	fclose(usuarios_cargados);
	printf("\033[0;33m");
	system("pause");		// se pausa la pantalla hasta que presione una tecla.
	printf("\033[0;33m");
	system("cls");
}

void juegos_tienda(struct juegos *tienda) {
	system("cls");
	FILE*archivo_juegos;

	archivo_juegos = fopen("juegos_cargados.txt", "rt");

	if (archivo_juegos == NULL) {
		printf("\n error al abrir juegos_cargadostxt...");
		exit(0);
	}

	printf("\033[0;33m");
	printf("--->>JUEGOS DISPONIBLES<<---\n\n");
	printf("\033[0m");
	while (!feof(archivo_juegos)) {

		fscanf(archivo_juegos, "%d|%f|%s\n", &tienda->id_juegos, &tienda->precio_juegos, tienda->Nombre_juegos);
		printf("ID:%d|Precio:%.2f|%s\n", tienda->id_juegos, tienda->precio_juegos, tienda->Nombre_juegos);
	}

	fclose(archivo_juegos);
	printf("\033[0;33m");
	system("pause");
	printf("\033[0m");
	system("cls");
}


void comprar_juegos(struct juegos *tienda, struct usuario *usuarios, struct usuario_compra *datos_compra){

	system("cls");
	FILE*usuarios_cargados = NULL;
	FILE *archivo_juegos = NULL;
	FILE *temporal_usuarios_cargados = NULL;

	archivo_juegos = fopen("juegos_cargados.txt", "rt");
	if (archivo_juegos == NULL) {
		printf("Error al abrir el archivo juegos_cargados.txt\n");
		exit(0);
	}

	int id_ingresado = -1; 		// aca inicializamos con un valor que sea valido para la condicion del while y tambien un id invalido para evitar problemas.
	int opcion2;
	int bandera1 = 0;
	float saldo_usuario = 0;	// se declara variable local a la funcion para usar de aux

	while (id_ingresado != 0) {
		rewind(archivo_juegos);
		while (!feof(archivo_juegos)) {
			fscanf(archivo_juegos, "%d|%f|%s\n", &tienda->id_juegos, &tienda->precio_juegos, tienda->Nombre_juegos);// se imprime por pantalla los juegos disponibles del txt
			printf("ID:%d|Precio:%.2f|%s\n", tienda->id_juegos, tienda->precio_juegos, tienda->Nombre_juegos);
		}
		printf("\033[0;33m");
		printf("Ingrese el ID del juego a comprar (o 0 para salir)\n");
		printf("\033[0m");
		scanf("%d", &id_ingresado);

		if (id_ingresado != 0) {


			rewind(archivo_juegos);
			while (! feof(archivo_juegos) ) {
				fscanf(archivo_juegos, "%d|%f|%s\n", &tienda->id_juegos, &tienda->precio_juegos, tienda->Nombre_juegos);
				if (id_ingresado == tienda->id_juegos) {		// verifico id ingresado dentro del txt

					printf("Juego seleccionado: %s\n", tienda->Nombre_juegos);
					printf("Ingrese su clave de usuario\n");
					scanf("%d", &datos_compra->contrasena);

					usuarios_cargados = fopen("usuarioscargados.txt", "rt");
					if (usuarios_cargados == NULL) {
						printf("Error al abrir usuarioscargados.txt\n");
						exit(0);
					}

					bandera1 = 0;
					while ( ! feof(usuarios_cargados) && bandera1 != 1) {
						fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios->Clave_usuario, &usuarios->saldo, usuarios->Nombre_usuario);
						if (datos_compra->contrasena == usuarios->Clave_usuario) {	// si la clave coincide con una del txt, se actualiza el saldo de esa linea/usuario.
							saldo_usuario = usuarios->saldo;
							bandera1 = 1;
						}
					}

					fclose(usuarios_cargados);

					if (bandera1 != 1) {
						printf("\033[0;31m");
						printf("Contrasena incorrecta , intenta de nuevo\n\n");
						printf("\033[0m");
					} else {
						printf("Continuar con el pago? (1 SI, 2 NO)\n");
						scanf("%d", &opcion2);
						if (opcion2 == 1) {
							if (saldo_usuario < tienda->precio_juegos) {
								printf("\033[0;31m");
								printf("Saldo insuficiente\n");
								printf("\033[0m");
							} else {
								saldo_usuario = (saldo_usuario - tienda->precio_juegos);	// se actuaiza el saldo del usuario
								printf("\033[0;32m");
								printf("Compra exitosa, su saldo actual es: %.2f\n", saldo_usuario);
								printf("\033[0m");
								printf("\033[0;33m");
								system("pause");
								printf("\033[0m");
								system("cls");

								usuarios_cargados = fopen("usuarioscargados.txt", "rt");
								if (usuarios_cargados == NULL) {
									printf("Error al abrir usuarioscargados.txt\n");
									exit(0);
								}

								temporal_usuarios_cargados = fopen("temporal_usuarios.txt", "wt");
								if (temporal_usuarios_cargados == NULL) {
									printf("Error al abrir temporal_usuarios.txt\n");
									exit(0);
								}

								while (!feof (usuarios_cargados)) {
									fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios->Clave_usuario, &usuarios->saldo, usuarios->Nombre_usuario);
									if (datos_compra->contrasena == usuarios->Clave_usuario) {
										fprintf(temporal_usuarios_cargados, "%d|%.2f|%s\n", usuarios->Clave_usuario, saldo_usuario, usuarios->Nombre_usuario); //se hizo la compra, se actualiza en temporal el saldo nuevo.
									} else {
										fprintf(temporal_usuarios_cargados, "%d|%.2f|%s\n", usuarios->Clave_usuario, usuarios->saldo, usuarios->Nombre_usuario); // si la contraseña no coincide, se carga con su saldo actual sin modificar.
									}
								}

								fclose(usuarios_cargados);
								fclose(temporal_usuarios_cargados);

								remove("usuarioscargados.txt");							// se elimina el archivo usuarioscargados ya que no tiene los datos actualizados
								rename("temporal_usuarios.txt", "usuarioscargados.txt");		// se reemplaza el nombre temporal por usuarioscargados para pisarlo.
							}
						} else {
							printf("\033[0;31m");
							printf("La compra ah sido cancelada\n");
							printf("\033[0m");
						}
					}
				}
			}

		}

	}

	fclose(archivo_juegos);
	system("cls");
}

void cargarsaldo(struct juegos *tienda, struct usuario* usuarios, struct usuario_compra*datos_compra) {





	FILE*usuarios_cargados;
	FILE*temporal_usuarios_cargados;
	FILE*archivobin;
	int opcion;
	int bandera = 0;
	char buffer[100];
	int bandera2 = 0;
	int bandera3 = 0;

	do {
        system("cls");
		printf("\033[0;33m");
		printf("----->>>>> CARGAR SALDO <<<<<-----\n\n");
		printf("\033[0m");
		printf("Seleccione metedo de pago: 1- VISA 2- MASTERCARD 3- PAYPAL 0-VOLVER\n");
		scanf("%d", &opcion);

		switch (opcion)
		{
			case 1:
			case 2:
			    bandera2=0;
			    bandera3=0;
			    bandera=0;
				printf("Ingrese su Numero de Tarjeta( 10 digitos)\n");
				scanf("%s", datos_compra->num_tarjeta);
				while (strlen(datos_compra->num_tarjeta) != 10) {		// se valida el tamaño del string.
					printf("numero de tarjeta invalido , debe contener (10 digitos)\n");
					fflush(stdin);
					scanf("%s", datos_compra->num_tarjeta);
				}

				usuarios_cargados = fopen("usuarioscargados.txt", "rt");
				if (usuarios_cargados == NULL) {
					printf("error al abrir usuarioscargados.txt");
					return;

				}
				do {
					printf("ingrese su clave de usuario\n");
					scanf("%d", &datos_compra->contrasena);
					rewind(usuarios_cargados);
					while (!feof(usuarios_cargados) && bandera3 != 1) {
						fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios->Clave_usuario, &usuarios->saldo, usuarios->Nombre_usuario);
						if (datos_compra->contrasena == usuarios->Clave_usuario) {	// se valida la clave nuevamente con los datos del txt.
							bandera3 = 1;
						}

					}
					if (bandera3 != 1) {
                        printf("\033[0;31m");
						printf("contrasena invalida , ingrese otra\n");
                        printf("\033[0m");
					}

				} while (bandera3 != 1);
				fclose(usuarios_cargados);

				do {

					bandera = 0;
					printf("ingrese su correo electronico(min 10 caracteres)\n");
					fflush(stdin);
					fgets(datos_compra->correo, sizeof(datos_compra->correo), stdin);

					strcpy(buffer, datos_compra->correo);	// se copia el correo y se recorre para validar abajo.

					for (int i = 0; i < strlen(buffer); i++) {
						if (buffer[i] == '@') {
							bandera += 1;
						}
						if (buffer[i] == '.') {
							bandera += 1;
						}

					}

				} while (bandera != 2 || strlen(buffer) < 10);
				printf("ingrese su numero de telefono(13 digitos)\n");
				fflush(stdin);
				scanf("%s", datos_compra->telefono);

				while (strlen(datos_compra->telefono) != 13) {

					printf("ingrese su numero de celular (13 digitos)\n");
					fflush(stdin);
					scanf("%s", datos_compra->telefono);
				}

				usuarios_cargados = fopen("usuarioscargados.txt", "rt");
				if (usuarios_cargados == NULL) {
					printf("error al abrir usuarioscargados.txt\n");
					return;
				}

				temporal_usuarios_cargados = fopen("temporal_usuarios.txt", "wt");
				if (temporal_usuarios_cargados == NULL) {
					printf("error al abrir temporal_usuarios\n");
					return;
				}

				printf("SALDO A CARGAR? (saldo max 5000)\n");
				scanf("%f", &datos_compra->saldo);

				while ( !feof (usuarios_cargados)) {

					fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios->Clave_usuario, &usuarios->saldo, usuarios->Nombre_usuario);
					if (datos_compra->contrasena == usuarios->Clave_usuario) {	// se busca coincidencia usuario/clave
						if (datos_compra->saldo <= 5000.00 && datos_compra->saldo>0) {	// valida cantidad a cargar
							usuarios->saldo = (usuarios->saldo + datos_compra->saldo);
							printf("\033[0;32m");
							printf("Saldo actualizado , Su saldo actual es: %.2f\n", usuarios->saldo);
							printf("\033[0m");
						}

						else {
							printf("\033[0;31m");
							printf("Ah  exedido el limite de saldo \n");
							printf("\033[0m");
							bandera2 = 1;
							printf("\033[0;33m");
							system("pause");
							printf("\033[0m");
							system("cls");
						}
					}

					fprintf(temporal_usuarios_cargados, "%d|%f|%s\n", usuarios->Clave_usuario, usuarios->saldo, usuarios->Nombre_usuario);	// se carga en temporal datos actualizados y no act.
				}

				fclose(usuarios_cargados);
				fclose(temporal_usuarios_cargados);

				if (bandera2 == 0) {
					remove("usuarioscargados.txt");								//NUEVAMENTE SE HACE INTERCAMBIO DE DATOS ENTRE ARCHIVOS.
					rename("temporal_usuarios.txt", "usuarioscargados.txt");
				} else {
					remove("temporal_usuarios.txt");
				}

				archivobin = fopen("recibo.bin", "wb");
				if (archivobin == NULL) {
					exit(0);
				}
				fwrite(datos_compra, sizeof(datos_compra), 1, archivobin);	// se carga datos de tarjeta en .bin
				fclose(archivobin);

				fclose(archivobin);
				archivobin = fopen("recibo.bin", "rb");
				if (archivobin == NULL) {
					exit(0);
				}

				if (bandera2 != 1) {

					while (fread(datos_compra, sizeof(datos_compra), 1, archivobin)) {		// se imprime recibo con datos leidos del .bin
						printf("\033[1;34m");
						printf("-->>RECIBO<<--\n\n");
						printf("\033[0m");
						printf("metodo de pago: tarjeta\n");
						printf("Numero de tarjeta: %s\n", datos_compra->num_tarjeta);
						printf("Numero de Telefono: %s\n", datos_compra->telefono);
						printf("clave de usuario: *******\n");
						printf("Saldo cargado:%2.f$\n", datos_compra->saldo);
						printf("Correo:%s\n", datos_compra->correo);

						printf("\033[0;33m");
                        system("pause");
                        printf("\033[0m");
                        system("cls");
					}

				}
				fclose(archivobin);

				break;

			case 3:
				do {
                     bandera3=0;
					bandera = 0;
					bandera2=0;

					printf("ingrese su correo electronico(min 10 caracteres)\n");
					fflush(stdin);
					fgets(datos_compra->correo, sizeof(datos_compra->correo), stdin);

					strcpy(buffer, datos_compra->correo);

					for (int i = 0; i < strlen(buffer); i++) {
						if (buffer[i] == '@') {
							bandera += 1;

						}
						if (buffer[i] == '.') {
							bandera += 1;
						}

					}

				} while (bandera != 2 || strlen(buffer) < 10);		// SE VALIDA UNICAMENTE CORREO (PAYPAL)

				usuarios_cargados = fopen("usuarioscargados.txt", "rt");
				if (usuarios_cargados == NULL) {
					printf("error al abrir usuarioscargados.txt");
					return;

				}
				do {
					printf("ingrese su clave de usuario\n");
					scanf("%d", &datos_compra->contrasena);
					rewind(usuarios_cargados);
					while (!feof(usuarios_cargados) && bandera3 != 1) {
						fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios->Clave_usuario, &usuarios->saldo, usuarios->Nombre_usuario);
						if (datos_compra->contrasena == usuarios->Clave_usuario) {	// nuevamente se valida clave del usuario
							bandera3 = 1;
						}

					}
					if (bandera3 != 1) {
                        printf("\033[0;31m");
						printf("contrasena invalida , ingrese otra\n");
                        printf("\033[0m");
					}

				} while (bandera3 != 1);
				fclose(usuarios_cargados);


				usuarios_cargados = fopen("usuarioscargados.txt", "rt");
				if (usuarios_cargados == NULL) {
					printf("error al abrir usuarioscargados.txt\n");
					return;
				}

				temporal_usuarios_cargados = fopen("temporal_usuarios.txt", "wt");
				if (temporal_usuarios_cargados == NULL) {
					printf("error al abrir temporal_usuarios\n");
					return;
				}

				printf("SALDO A CARGAR?(saldo max 5000)\n");
				scanf("%f", &datos_compra->saldo);

				while ( !feof(usuarios_cargados)) {
					fscanf(usuarios_cargados, "%d|%f|%s\n", &usuarios->Clave_usuario, &usuarios->saldo, usuarios->Nombre_usuario);
					if (datos_compra->contrasena == usuarios->Clave_usuario) {		// NUEVAMENTE SE VALIDA CLAVE y SALDO A CARGAR
						if (datos_compra->saldo < 5000.00) {
							usuarios->saldo = (usuarios->saldo + datos_compra->saldo);
							printf("\033[0;32m");
							printf("Saldo actualizado , Su saldo actual es: %.2f\n", usuarios->saldo);
							printf("\033[0m");
						}

						else {
							printf("\033[0;31m");
							printf("Ah  exedido el limite de saldo\n");
							printf("\033[0m");
							bandera2 = 1;
							printf("\033[0;33m");
							system("pause");
							printf("\033[0m");
							system("cls");
						}
					}

					fprintf(temporal_usuarios_cargados, "%d|%f|%s\n", usuarios->Clave_usuario, usuarios->saldo, usuarios->Nombre_usuario);
				}

				fclose(usuarios_cargados);
				fclose(temporal_usuarios_cargados);

				if (bandera2 == 0) {
					remove("usuarioscargados.txt");
					rename("temporal_usuarios.txt", "usuarioscargados.txt");
				} else {
					remove("temporal_usuarios.txt");
				}

				archivobin = fopen("recibo.bin", "wb");
				if (archivobin == NULL) {
					exit(0);
				}
				fwrite(datos_compra, sizeof(datos_compra), 1, archivobin);
				fclose(archivobin);

				fclose(archivobin);
				archivobin = fopen("recibo.bin", "rb");
				if (archivobin == NULL) {
					exit(0);
				}

				if (bandera2 != 1) {

					while (fread(datos_compra, sizeof(datos_compra), 1, archivobin)) {
						printf("\033[1;34m");
						printf("-->>RECIBOO<<--\n\n");
						printf("\033[0m");
						printf("Metodo de pago: paypal\n");
						printf("contrasena: *******\n");
						printf("Saldo cargado:%2.f$\n", datos_compra->saldo);
						printf("Correo:%s\n", datos_compra->correo);

                        printf("\033[0;33m");
                        system("pause");
                        printf("\033[0m");
                        system("cls");
					}

				}

				fclose(archivobin);

				break;
			case 0:
				printf("Adios...\n");
				break;
			default:
				printf("opcion incorrecta\n");
				break;

		}
	} while (opcion != 0);

	system("cls");
}

void ayuda_usuario () {
	system("cls");

	FILE*archivo_ayuda;
	char ayuda[300];

	archivo_ayuda = fopen("ayudaysoporte.txt", "rt");
	if (archivo_ayuda == NULL) {
		printf("error al abrir el archivo ayuda y soporte\n");
		exit(0);
	}

	while (!feof(archivo_ayuda)) {
		fgets(ayuda, sizeof(ayuda), archivo_ayuda);
		printf("%s\n", ayuda);
	}
	printf("\033[1;34m");
	system("pause");
	printf("\033[0m");
	system("cls");

}

