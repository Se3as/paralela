

#include <stdio.h>
#include <unistd.h>
#include "Semaforo.h"


/*
 * 
 */
int primero() {
    printf( "Voy primero\n" );
    return 0;
}


/*
 * 
 */
int segundo() {
   printf( "Voy segundo\n" );
   return 0;
}


/*
 *  Este método explícitamente llama a los métodos "Primero" y "Segundo" para que la salida
 *  se despliegue en orden
 */
int pruebaSerial() {

   primero();
   segundo();

   return 0;
}

int main() {
    Semaforo s( 0 );	// El semáforo debe estar inicializado en cero

    pruebaSerial();

    if ( ! fork() ) {
       primero();
       // Aqui debemos indicar que esta primera parte ya finalizó (signal)
       s.Signal();
    }
    else {
       // Para tener el mismo orden que la versión serial, aqui debemos esperar por el semáforo (wait)
       s.Wait();
       segundo();
    }

}
/*
   Salida esperada:
     Voy primero
     Voy segundo
     Voy primero
     Voy segundo
*/
