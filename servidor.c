/****************************************************
*
*	Fecha: 14/10/2025
*	Autor: Santiago Bautista Velásquez
*	Materia: Sistemas Operativos
*	Tema: Comunicación entre procesos mediante FIFO (Servidor)
*
*	Descripción:
*	Este programa implementa el proceso SERVIDOR usando un archivo FIFO
*	para la comunicación entre procesos. El servidor lee cadenas enviadas
*	por el cliente, las invierte y las devuelve. El programa finaliza
*	cuando recibe la palabra "end".
*
*******************************************************/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO_FILE "/tmp/fifo_twoway"

void reverse_string(char *);

int main() {
   int fd;
   char readbuf[80];
   char end[10];
   int to_end;
   int read_bytes;
   
   /* Crear el FIFO si no existe */
   mkfifo(FIFO_FILE, S_IFIFO|0640);

   /* Definir palabra para terminar la ejecución */
   strcpy(end, "end");

   /* Abrir el FIFO en modo lectura/escritura */
   fd = open(FIFO_FILE, O_RDWR);

   while(1) {
      /* Leer datos enviados por el cliente */
      read_bytes = read(fd, readbuf, sizeof(readbuf));

      /* Terminar la cadena con '\0' para evitar basura en pantalla */
      readbuf[read_bytes] = '\0';

      printf("FIFOSERVER: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      to_end = strcmp(readbuf, end);
      
      /* Si el cliente envía "end", se cierra el FIFO y finaliza */
      if (to_end == 0) {
         close(fd);
         break;
      }

      /* Invertir la cadena recibida */
      reverse_string(readbuf);
      printf("FIFOSERVER: Sending Reversed String: \"%s\" and length is %d\n", readbuf, (int) strlen(readbuf));

      /* Enviar cadena invertida al cliente */
      write(fd, readbuf, strlen(readbuf));

      /*
      sleep - Esto permite que el otro proceso (cliente) lea la respuesta.
      Sin esta pausa, el mismo servidor podría leer el mensaje enviado.
      */
      sleep(2);
   }
   return 0;
}

/*-------------------------------------------------------------
* Función: reverse_string
* Descripción:
*   Invierte los caracteres de una cadena dada.
*-------------------------------------------------------------*/
void reverse_string(char *str) {
   int last, limit, first;
   char temp;
   last = strlen(str) - 1;
   limit = last/2;
   first = 0;
   
   while (first < last) {
      temp = str[first];
      str[first] = str[last];
      str[last] = temp;
      first++;
      last--;
   }
   return;
}
