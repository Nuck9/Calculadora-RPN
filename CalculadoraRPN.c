#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK 9

double stack[MAX_STACK];
int top = 0; // cantidad de elementos en la pila

void mostrarPila() {
    printf("\n--- Pila ---\n");
    if (top == 0) {
        printf("(vacía)\n");
    } else {
        for (int i = 0; i < top; i++) {
            printf("[%d] %.2f\n", i + 1, stack[i]);
        }
    }
    printf("------------\n");
}

void push(double valor) {
    if (top >= MAX_STACK) {
        printf("Error: la pila está llena.\n");
        return;
    }
    // Desplazar todos hacia abajo (suben de posición)
    for (int i = top; i > 0; i--) {
        stack[i] = stack[i - 1];
    }
    stack[0] = valor; // nuevo valor en la posición 1
    top++;
}

double pop() {
    if (top <= 0) {
        printf("Error: la pila está vacía.\n");
        return 0;
    }
    double valor = stack[0];
    // Desplazar todos hacia arriba (bajan de posición)
    for (int i = 0; i < top - 1; i++) {
        stack[i] = stack[i + 1];
    }
    top--;
    return valor;
}

void limpiarUltima() {
    if (top > 0) {
        top--;
        printf("Última posición eliminada.\n");
    } else {
        printf("La pila ya está vacía.\n");
    }
}

void limpiarTodo() {
    top = 0;
    printf("Pila limpiada.\n");
}

void operar(char op) {
    if (top < 2) {
        printf("Error: se necesitan al menos 2 números para operar.\n");
        return;
    }
    double a = pop();
    double b = pop();
    double resultado = 0;

    switch (op) {
        case '+': resultado = a + b; break;
        case '-': resultado = a - b; break;
        case '*': resultado = a * b; break;
        case '/':
            if (b == 0) {
                printf("Error: división por cero.\n");
                push(b);
                push(a);
                return;
            }
            resultado = a / b;
            break;
        default:
            printf("Operador inválido.\n");
            push(b);
            push(a);
            return;
    }
    push(resultado);
    printf("Operación realizada. Resultado: %.2f\n", resultado);
}

int main() {
    int opcion;
    double numero;
    char operador;

    do {
        mostrarPila();
        printf("\nMenú:\n");
        printf("1. Ingresar número\n");
        printf("2. Ingresar operación (+, -, *, /)\n");
        printf("3. Limpiar última posición\n");
        printf("4. Limpiar todo\n");
        printf("0. Salir\n");
        printf("Opción: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                printf("Ingrese número: ");
                scanf("%lf", &numero);
                push(numero);
                break;
            case 2:
                printf("Ingrese operación (+, -, *, /): ");
                scanf(" %c", &operador);
                operar(operador);
                break;
            case 3:
                limpiarUltima();
                break;
            case 4:
                limpiarTodo();
                break;
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opción inválida.\n");
        }
    } while (opcion != 0);

    return 0;
}

