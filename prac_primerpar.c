#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Necesaria para gestión de memoria si fuera compleja

#define MAX_P 3    // Los parciales suelen ser fijos por semestre
#define MIN_APROBAR 6.0

int main() {
    int numM, numA;
    int opcion, p, m, a;

    printf("=== CONFIGURACION INICIAL DEL SISTEMA ===\n");
    printf("¿Cuantas MATERIAS desea registrar?: ");
    scanf("%d", &numM);
    printf("¿Cuantos ALUMNOS desea registrar?: ");
    scanf("%d", &numA);

    // --- Declaración de Arreglos de Tamaño Variable (VLA) ---
    // Estos arreglos ahora dependen de las variables numM y numA
    float cal[MAX_P][numM][numA];
    char nombresA[numA][50];

    
    char nombresM[numM][30];

    // Inicialización de la matriz 3D
    for(p=0; p<MAX_P; p++)
        for(m=0; m<numM; m++)
            for(a=0; a<numA; a++)
                cal[p][m][a] = 0.0;

    // --- 1. CAPTURA DE NOMBRES ---
    printf("\n--- REGISTRO DE NOMBRES ---\n");
    for(a = 0; a < numA; a++) {
        printf("Nombre del Alumno %d: ", a + 1);
        scanf("%s", nombresA[a]);
    }
    for(m = 0; m < numM; m++) {
        printf("Nombre de la Materia %d: ", m + 1);
        scanf("%s", nombresM[m]);
    }

    // --- 2. MENU PRINCIPAL ---
    do {
        printf("\n======================================\n");
        printf("   GESTOR DINAMICO (%d Mat / %d Alu)\n", numM, numA);
        printf("======================================\n");
        printf("1. Capturar Notas por Parcial/Materia\n");
        printf("2. Ver Tablas de Resultados\n");
        printf("3. Modificar una Calificacion\n");
        printf("4. Reporte de Maximos y Minimos\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1: 
                printf("\n--- MATERIAS DISPONIBLES ---\n");
                for(m=0; m<numM; m++) printf("%d. %s\n", m+1, nombresM[m]);
                
                printf("\nSeleccione Materia (1-%d): ", numM);
                scanf("%d", &m);
                printf("Seleccione Parcial (1-%d): ", MAX_P);
                scanf("%d", &p);

                if((m < 1 || m > numM) || (p < 1 || p > MAX_P)) {
                    printf("!! Error: Seleccion fuera de rango !!\n");
                } else {
                    m--; p--; 
                    printf("\nNotas para %s - Parcial %d:\n", nombresM[m], p+1);
                    for(a = 0; a < numA; a++) {
                        float temp;
                        do {
                            printf("  Nota de %s: ", nombresA[a]);
                            scanf("%f", &temp);
                            if(temp < 0.0 || temp > 10.0) printf("   [!] Invalido (0-10)\n");
                        } while(temp < 0.0 || temp > 10.0);
                        cal[p][m][a] = temp;
                    }
                }
                break;

            case 2: 
                for(m = 0; m < numM; m++) {
                    // Usamos un arreglo dinámico para las sumas de columna
                    float sumaColumna[numA]; 
                    for(int i=0; i<numA; i++) sumaColumna[i] = 0;

                    printf("\n>>> TABLA: %s <<<\n", nombresM[m]);
                    printf("%-15s", " "); 
                    for(a=0; a<numA; a++) printf("%-12s", nombresA[a]);
                    printf("| Prom. Parcial\n");
                    
                    for(p = 0; p < MAX_P; p++) {
                        float sumaFila = 0;
                        printf("Parcial %d   ", p + 1);
                        for(a = 0; a < numA; a++) {
                            printf("%-12.1f", cal[p][m][a]);
                            sumaFila += cal[p][m][a];
                            sumaColumna[a] += cal[p][m][a];
                        }
                        printf("| %.2f\n", sumaFila / numA);
                    }
                    printf("---------------------------------------------------------------------------\n");
                    printf("%-12s", "Prom. Final");
                    for(a = 0; a < numA; a++) {
                        float promFinal = sumaColumna[a] / MAX_P;
                        printf("%-12.1f[%c]", promFinal, (promFinal >= MIN_APROBAR ? 'A' : 'R'));
                    }
                    printf("\n");
                }
                break;

            case 3:
                printf("\nIndique: Parcial(1-3), Materia(1-%d), Alumno(1-%d): ", numM, numA);
                scanf("%d %d %d", &p, &m, &a);
                if((p < 1 || p > MAX_P) || (m < 1 || m > numM) || (a < 1 || a > numA)) {
                    printf("Indices invalidos.\n");
                } else {
                    printf("Nueva nota: ");
                    scanf("%f", &cal[p-1][m-1][a-1]);
                }
                break;

            case 4:
                for(p = 0; p < MAX_P; p++) {
                    float max = -1.0, min = 11.0;
                    int aMax=0, mMax=0, aMin=0, mMin=0;
                    for(m = 0; m < numM; m++) {
                        for(a = 0; a < numA; a++) {
                            if(cal[p][m][a] > max) { max = cal[p][m][a]; aMax = a; mMax = m; }
                            if(cal[p][m][a] < min) { min = cal[p][m][a]; aMin = a; mMin = m; }
                        }
                    }
                    printf("\n[P%d] MAX: %.1f (%s en %s) | MIN: %.1f (%s en %s)", 
                           p+1, max, nombresA[aMax], nombresM[mMax], min, nombresA[aMin], nombresM[mMin]);
                }
                printf("\n");
                break;
        }
    } while(opcion != 5);

    return 0;
}
