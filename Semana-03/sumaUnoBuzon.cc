/**
  * Suma uno a un total mil veces por cada proceso generado
  * Recibe como parametro la cantidad de procesos que se quiere arrancar
  *
  * Author: Programacion Concurrente (Francisco Arroyo)
  *
  * Version: 2020/Ago/08
 **/

#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/time.h>

#include "Buzon.h"

#define TIPO 1

/*
 *  Do some work, by now add one to a variable
 */
void AddOne( Buzon &buzon ) {
   Mensaje msg;
   msg.mtype = TIPO;

   for (int i = 0; i < 1000; i++ ) {
      msg.times = 1;
      buzon.Enviar(&msg, sizeof(msg), TIPO);
      usleep( 1 );
   }

   exit( 0 );

}

/*
 *
 */
void startTimer( struct timeval * timerStart) {
   gettimeofday( timerStart, NULL );
}

/*
 *  time elapsed in ms
 */
double getTimer( struct timeval timerStart ) {
   struct timeval timerStop, timerElapsed;

   gettimeofday(&timerStop, NULL);
   timersub(&timerStop, &timerStart, &timerElapsed);
   return timerElapsed.tv_sec*1000.0+timerElapsed.tv_usec/1000.0;
}

int main( int argc, char ** argv ) {
   long procesos;
   int proceso;
   struct timeval timerStart;
   double used;
   Buzon m;

   procesos = 100;


   if ( argc > 1 ) {
      procesos = atol( argv[ 1 ] );
   }

   startTimer( & timerStart );

   for(int i = 0; i < procesos; ++i) {
        pid_t pid = fork();
        if(pid == 0) {
            AddOne(m);  // Este proceso hijo envia 1000 mensajes al buzon
        }
   }

   for(int i = 0; i < procesos; ++i) {
        int status;
        wait(&status);  // Espero a que todos los hijos terminen
   }

   long total = 0;
   Mensaje msg;
   ssize_t st;

   while((st = m.Recibir(&msg, sizeof(msg) - sizeof(long), TIPO)) > 0) {
        total += msg.times; // Suma total
   }

   printf("Fork + Buzon version: total acumulado = %ld\n", total);
}
