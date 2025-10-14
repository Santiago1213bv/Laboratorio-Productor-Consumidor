/****************************************************
*
*	Fecha: 14/10/2025
*	Autor: Santiago Bautista Velásquez
*	Materia: Sistemas Operativos
*	Tema: Comunicación entre procesos mediante FIFO (Cliente)
*
*	Descripción:
*	Este programa implementa el proceso CLIENTE que se comunica con
*	un servidor a través de una tubería con nombre (FIFO).
*	El cliente envía cadenas de texto al servidor, recibe las
*	cadenas invertidas y las muestra en pantalla.
*	El proceso finaliza cuando se envía la palabra "end".
*
*******************************************************/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO_FILE "/tmp/fifo_twoway"

int main() {
   int fd;
   char readbuf[80];
   char writebuf[80];
   int end_process;
   int stringlen;
   char end_str[5];

   /* Crear el FIFO si no existe */
   mkfifo(FIFO_FILE, S_IFIFO|0640);

   /* Abrir el FIFO en modo lectura/escritura */
   fd = open(FIFO_FILE, O_RDWR);

   strcpy(end_str, "end");

   while (1) {
      /* Leer cadena desde el teclado */
      printf("Enter string: ");
      fgets(writebuf, sizeof(writebuf), stdin);
      writebuf[strlen(writebuf) - 1] = '\0';
      printf("CLIENT: Sending string: \"%s\" and length is %d\n", writebuf, (int)strlen(writebuf));

      /* Escribir la cadena en el FIFO */
      write(fd, writebuf, strlen(writebuf));

      /* Comparar si se envió "end" */
      end_process = strcmp(writebuf, end_str);
      if (end_process == 0) {
         close(fd);
         break;
      }

      /* Leer respuesta del servidor (cadena invertida) */
      read(fd, readbuf, sizeof(readbuf));
      printf("CLIENT: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      printf("\n");
   }

   return 0;
}
