
/*
TRABAJO PRACTICO INTEGRADOR
Programa 'FitnessPlus'
Integrantes: Agustin Singh.
*/


#include <stdio.h>
#include <string.h>

#define MAX_SOCIOS 390 // Defino maximo porque es la suma de todos los limites de las sucursales

// PROTOTIPOS
void menu(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);
void cargaSocios(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int *n_socios);
int validarSocios();
int validarEdad();
int validacionDNI();
int validarSucursal();
int validarMembresia();
void listaSocios(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);
void ordenarSocios(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);
void listaSocios_Sucursales(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);
void ordenarSucursalApellido(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);
void listaSucursales(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);
void buscarSocio(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);
void mostrarEstadisticas(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios);

int main()
{
    char socio[MAX_SOCIOS][50], sucursal[MAX_SOCIOS][4], membresia[MAX_SOCIOS][4];
    int dniSocio[MAX_SOCIOS], edad[MAX_SOCIOS];
    float importe_total[MAX_SOCIOS];
    int n_socios = 0;

    cargaSocios(socio, sucursal, membresia, dniSocio, importe_total, edad, &n_socios);
    menu(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
    return 0;
}

// carga de socios 
void cargaSocios(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int *n_socios)
{
    int esMenor, formadepago;
    float importeTemp;

    printf("Ingrese la cantidad de socios que desea registrar.\n");
    *n_socios = validarSocios();//Uilizamos parametro por referencia para que se quede guardado en la memoria y volver a usarlo

    for (int i = 0; i < *n_socios; i++)
    {
        printf("Ingrese el nombre del socio numero %d: \n", i + 1);
        fgets(socio[i], sizeof(socio[i]), stdin);
        socio[i][strcspn(socio[i], "\n")] = '\0';

        printf("Ingrese el DNI:\n");
        dniSocio[i] = validacionDNI();

        printf("Ingrese la edad del socio:\n");
        edad[i] = validarEdad();
        if (edad[i] < 18)
        {
            esMenor = 1;
        }

        printf("Ingrese la sede: (1-Cordoba, 2-Rosario, 3-Mar Del Plata, 4-Buenos Aires)\n");
        int sede = validarSucursal();
        switch (sede)
        {
        case 1:
            strcpy(sucursal[i], "CBA");
            break;
        case 2:
            strcpy(sucursal[i], "ROS");
            break;
        case 3:
            strcpy(sucursal[i], "MDP");
            break;
        case 4:
            strcpy(sucursal[i], "BUE");
            break;
        }

        printf("Ingrese la membresia contratada: (1-Basica, 2-Estandar, 3-Premium)\n");
        int membresia_cargada = validarMembresia();
        switch (membresia_cargada)
        {
        case 1:
            strcpy(membresia[i], "BAS");
            importeTemp = 12000;
            break;
        case 2:
            strcpy(membresia[i], "STD");
            importeTemp = 18000;
            break;
        case 3:
            strcpy(membresia[i], "PRE");
            importeTemp = 25000;
            break;
        }

        if (esMenor == 1)
        {
            importeTemp = importeTemp - (importeTemp * 0.2);
        }

        printf("Ingrese la forma de pago:\n");
        printf("1- Efectivo\n2- Transferencia/Debito\n3- Tarjeta de credito\n");
        scanf("%d", &formadepago);
        getchar();

        while (formadepago < 1 || formadepago > 3)
        {
            printf("Opcion invalida. Ingrese nuevamente:\n");
            scanf("%d", &formadepago);
            getchar();
        }

        if (formadepago == 3)
        {
            importeTemp = importeTemp + (importeTemp * 0.05);
        }
        importe_total[i] = importeTemp;
    }
}

int validarSocios()
{
    int n;
    scanf("%d", &n);
    getchar();
    while (n <= 0 || n > MAX_SOCIOS)
    {
        if (n > MAX_SOCIOS)
            printf("La cantidad maxima de socios es %d.\n", MAX_SOCIOS);
        else
            printf("Debe ingresar al menos un socio.\n");
        scanf("%d", &n);
        getchar();
    }
    return n;
}

int validacionDNI()
{
    int dni, temp, digitos, primerDigito;
    do
    {
        scanf("%d", &dni);
        if (dni <= 0)
        {
            printf("DNI invalido. Ingrese un numero positivo.\n");
            continue;
        }
        temp = dni;
        digitos = 0;
        while (temp > 0)
        {
            temp /= 10;
            digitos++;
        }
        primerDigito = dni;
        while (primerDigito >= 10)
            primerDigito /= 10;

        if (digitos >= 7 && digitos <= 8 && primerDigito >= 2 && primerDigito <= 5)
            return dni;
        else
            printf("DNI invalido. Debe tener entre 7 y 8 dígitos y comenzar con 2, 3, 4 o 5.\n");
    } while (1);
}

int validarEdad()
{
    int edad;
    scanf("%d", &edad);
    getchar();
    while (edad < 10 || edad > 100)
    {
        printf("Ingrese una edad valida (entre 10 y 100): ");
        scanf("%d", &edad);
        getchar();
    }
    return edad;
}

int validarSucursal()
{
    int opcion;
    printf("1. Cordoba\n2. Rosario\n3. Mar del Plata\n4. Buenos Aires\n");
    scanf("%d", &opcion);
    getchar();
    while (opcion < 1 || opcion > 4)
    {
        printf("Opcion invalida. Elija entre 1 y 4.\n");
        scanf("%d", &opcion);
        getchar();
    }
    return opcion;
}

int validarMembresia()
{
    int opcion;
    printf("1. Basica\n2. Estandar\n3. Premium\n");
    scanf("%d", &opcion);
    getchar();
    while (opcion < 1 || opcion > 3)
    {
        printf("Opcion invalida. Elija 1, 2 o 3.\n");
        scanf("%d", &opcion);
        getchar();
    }
    return opcion;
}

// MENU
void menu(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    int opc;
    printf("Bienvenido al menu de FITNESSPLUS!\n");
    printf("----------------------------------\n");
    do
    {
        printf("1- Mostrar lista de socios ordenada por Apellido y Nombre\n");
        printf("2- Mostrar lista de socios ordenada por Sede y Apellido-Nombre\n");
        printf("3- Mostrar lista de sucursales\n");
        printf("4- Buscar por socio\n");
        printf("5- Mostrar estadisticas\n");
        printf("6- Salir\n");
        scanf("%d", &opc);
        getchar();
        if (opc < 1 || opc > 6)
        {
            printf("La opcion ingresada no es valida, intente nuevamente.\n");
            continue;
        }
        switch (opc)
        {
        case 1:
            listaSocios(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
            break;
        case 2:
            listaSocios_Sucursales(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
            break;
        case 3:
            listaSucursales(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
            break;
        case 4:
            buscarSocio(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
            break;
        case 5:
            mostrarEstadisticas(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
            break;
        case 6:
            printf("Gracias por usar el sistema de gestión FitnessPlus.\n");
            break;
        }
    } while (opc != 6);
}

// PUNTO 1
void listaSocios(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    ordenarSocios(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
    printf("\nLISTA DE SOCIOS ORDENADA POR APELLIDO Y NOMBRE:\n");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < n_socios; i++)
    {
        printf("Apellido y Nombre: %s\n", socio[i]);
        printf("DNI: %d\n", dniSocio[i]);
        printf("Edad: %d\n", edad[i]);
        printf("Sede: %s\n", sucursal[i]);
        printf("Tipo de membresia: %s\n", membresia[i]);
        printf("Importe mensual: $%.2f\n", importe_total[i]);
        printf("-----------------------------------------------\n");
    }
}

void ordenarSocios(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    // Ordenamiento socios por selección
    for (int i = 0; i < n_socios - 1; i++)
    {
        int posMin = i;
        for (int j = i + 1; j < n_socios; j++)
        {
            if (strcmp(socio[j], socio[posMin]) < 0)
                posMin = j;
        }
        if (posMin != i)
        {
            char aux[50];
            strcpy(aux, socio[i]);
            strcpy(socio[i], socio[posMin]);
            strcpy(socio[posMin], aux);

            char auxSuc[4];
            strcpy(auxSuc, sucursal[i]);
            strcpy(sucursal[i], sucursal[posMin]);
            strcpy(sucursal[posMin], auxSuc);

            char auxMem[4];
            strcpy(auxMem, membresia[i]);
            strcpy(membresia[i], membresia[posMin]);
            strcpy(membresia[posMin], auxMem);

            int auxDNI = dniSocio[i];
            dniSocio[i] = dniSocio[posMin];
            dniSocio[posMin] = auxDNI;

            int auxEdad = edad[i];
            edad[i] = edad[posMin];
            edad[posMin] = auxEdad;

            float auxImp = importe_total[i];
            importe_total[i] = importe_total[posMin];
            importe_total[posMin] = auxImp;
        }
    }
}

// PUNTO 2
void listaSocios_Sucursales(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    ordenarSucursalApellido(socio, sucursal, membresia, dniSocio, importe_total, edad, n_socios);
    printf("\nLISTA DE SOCIOS ORDENADA POR SEDE Y APELLIDO-NOMBRE:\n");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < n_socios; i++)
    {
        printf("Sede: %s\n", sucursal[i]);
        printf("Apellido y Nombre: %s\n", socio[i]);
        printf("DNI: %d\n", dniSocio[i]);
        printf("Tipo de membresia: %s\n", membresia[i]);
        printf("Importe mensual: $%.2f\n", importe_total[i]);
        printf("------------------------------------------------------\n");
    }
}
    // Ordenamiento sucursal 
void ordenarSucursalApellido(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    char aux[50], auxSuc[4], auxMem[4];
    for (int i = 0; i < n_socios - 1; i++)
    {
        int posMin = i;
        for (int j = i + 1; j < n_socios; j++)
        {
            int cmpSuc = strcmp(sucursal[j], sucursal[posMin]);
            if (cmpSuc < 0 || (cmpSuc == 0 && strcmp(socio[j], socio[posMin]) < 0))
                posMin = j;
        }
        if (posMin != i)
        {

            strcpy(aux, socio[i]);
            strcpy(socio[i], socio[posMin]);
            strcpy(socio[posMin], aux);

            strcpy(auxSuc, sucursal[i]);
            strcpy(sucursal[i], sucursal[posMin]);
            strcpy(sucursal[posMin], auxSuc);

            strcpy(auxMem, membresia[i]);
            strcpy(membresia[i], membresia[posMin]);
            strcpy(membresia[posMin], auxMem);

            int auxDNI = dniSocio[i];
            dniSocio[i] = dniSocio[posMin];
            dniSocio[posMin] = auxDNI;

            int auxEdad = edad[i];
            edad[i] = edad[posMin];
            edad[posMin] = auxEdad;

            float auxImp = importe_total[i];
            importe_total[i] = importe_total[posMin];
            importe_total[posMin] = auxImp;
        }
    }
}

// PUNTO 3
void listaSucursales(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    int cont_CBA = 0, cont_ROS = 0, cont_MDP = 0, cont_BUE = 0;
    float total_CBA = 0, total_ROS = 0, total_MDP = 0, total_BUE = 0;

    for (int i = 0; i < n_socios; i++)
    {
        if (strcmp(sucursal[i], "CBA") == 0)
        {
            cont_CBA++;
            total_CBA += importe_total[i];
        }
        else if (strcmp(sucursal[i], "ROS") == 0)
        {
            cont_ROS++;
            total_ROS += importe_total[i];
        }
        else if (strcmp(sucursal[i], "MDP") == 0)
        {
            cont_MDP++;
            total_MDP += importe_total[i];
        }
        else if (strcmp(sucursal[i], "BUE") == 0)
        {
            cont_BUE++;
            total_BUE += importe_total[i];
        }
    }
    float total_general = total_CBA + total_ROS + total_MDP + total_BUE;

    printf("\n-----------------------------------------------\n");
    printf("RESUMEN POR SEDE:\n");
    printf("-----------------------------------------------\n");
    printf("CODIGO SEDE\tCANTIDAD SOCIOS\tIMPORTE TOTAL RECAUDADO\n");
    printf("CBA\t\t%d\t\t$%.2f\n", cont_CBA, total_CBA);
    printf("ROS\t\t%d\t\t$%.2f\n", cont_ROS, total_ROS);
    printf("MDP\t\t%d\t\t$%.2f\n", cont_MDP, total_MDP);
    printf("BUE\t\t%d\t\t$%.2f\n", cont_BUE, total_BUE);
    printf("-----------------------------------------------\n");
    printf("TOTAL GENERAL:\t\t\t$%.2f\n", total_general);
    printf("-----------------------------------------------\n");
}

// PUNTO 4
void buscarSocio(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    printf("\nIngrese el DNI del socio que desea buscar:\n");
    int dniBuscado = validacionDNI(); // volvemos a utilizar la funcion validacion DNI para la busqueda
    int encontrado = 0;

    for (int i = 0; i < n_socios && !encontrado; i++)
    {
        if (dniSocio[i] == dniBuscado)
        {
            printf("\nSOCIO ENCONTRADO:\n");
            printf("-----------------------------------------------\n");
            printf("Apellido y Nombre: %s\n", socio[i]);
            printf("DNI: %d\n", dniSocio[i]);
            printf("Edad: %d\n", edad[i]);
            printf("Sede: %s\n", sucursal[i]);
            printf("Tipo de membresia: %s\n", membresia[i]);
            printf("Importe mensual a pagar: $%.2f\n", importe_total[i]);
            printf("-----------------------------------------------\n");
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("\nNo existe socio con ese DNI.\n");
}

// PUNTO 5
void mostrarEstadisticas(char socio[][50], char sucursal[][4], char membresia[][4], int dniSocio[], float importe_total[], int edad[], int n_socios)
{
    float porc_CBA = 0, porc_ROS = 0, porc_MDP = 0, porc_BUE = 0, porc_menores_CBA = 0, porc_menores_ROS = 0, porc_menores_MDP = 0, porc_menores_BUE = 0;
    int maxSocios = 0;
    int cont_CBA = 0, cont_ROS = 0, cont_MDP = 0, cont_BUE = 0;
    int menores_CBA = 0, menores_ROS = 0, menores_MDP = 0, menores_BUE = 0;
    char sedeMayor[4];

    for (int i = 0; i < n_socios; i++)
    {
        if (strcmp(sucursal[i], "CBA") == 0)
        {
            cont_CBA++;
            if (edad[i] < 18)
                menores_CBA++;
        }
        else if (strcmp(sucursal[i], "ROS") == 0)
        {
            cont_ROS++;
            if (edad[i] < 18)
                menores_ROS++;
        }
        else if (strcmp(sucursal[i], "MDP") == 0)
        {
            cont_MDP++;
            if (edad[i] < 18)
                menores_MDP++;
        }
        else if (strcmp(sucursal[i], "BUE") == 0)
        {
            cont_BUE++;
            if (edad[i] < 18)
                menores_BUE++;
        }
    }
    porc_CBA = cont_CBA * 100 / n_socios;
    porc_ROS = cont_ROS * 100 / n_socios;
    porc_MDP = cont_MDP * 100 / n_socios;
    porc_BUE = cont_BUE * 100 / n_socios;

    if (cont_CBA > 0)
    {
        porc_menores_CBA = menores_CBA * 100 / cont_CBA;
    }
    if (cont_ROS > 0)
    {
        porc_menores_ROS = menores_ROS * 100 / cont_ROS;
    }
    if (cont_MDP > 0)
    {
        porc_menores_MDP = menores_MDP * 100 / cont_MDP;
    }
    if (cont_BUE > 0)
    {
        porc_menores_BUE = menores_BUE * 100 / cont_BUE;
    }
    maxSocios = cont_CBA; //elegimos Cordoba como sede ejemplo
    strcpy(sedeMayor, "CBA");
    if (cont_ROS > maxSocios)
    {
        maxSocios = cont_ROS;
        strcpy(sedeMayor, "ROS");
    }
    if (cont_MDP > maxSocios)
    {
        maxSocios = cont_MDP;
        strcpy(sedeMayor, "MDP");
    }
    if (cont_BUE > maxSocios)
    {
        maxSocios = cont_BUE;
        strcpy(sedeMayor, "BUE");
    }
    printf("\n-----------------------------------------------\n");
    printf("ESTADISTICAS GENERALES DE FITNESSPLUS\n");
    printf("-----------------------------------------------\n");
    printf("Total de socios registrados: %d\n", n_socios);
    printf("Porcentaje de socios por sede:\n");
    printf("Cordoba: %.2f%%\n", porc_CBA);
    printf("Rosario: %.2f%%\n", porc_ROS);
    printf("Mar Del Plata: %.2f%%\n", porc_MDP);
    printf("Buenos Aires: %.2f%%\n", porc_BUE);
    printf("-----------------------------------------------\n");
    printf("Sede con mayor cantidad de socios: %s (%d socios)\n", sedeMayor, maxSocios);
    printf("-----------------------------------------------\n");
    printf("Porcentaje de socios menores de edad por sede:\n");
    printf("Cordoba %.2f%%\n", porc_menores_CBA);
    printf("Rosario: %.2f%%\n", porc_menores_ROS);
    printf("Mar Del Plata: %.2f%%\n", porc_menores_MDP);
    printf("Buenos Aires: %.2f%%\n", porc_menores_BUE);
    printf("-----------------------------------------------\n");
}