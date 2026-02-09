// lanzador_CS.c

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

int main(int argc, const char *argv[])
{

  int i, nComandos;
  pid_t pid;
  struct timespec t0, t1;
  double tej;
  if (argc < 3 || (strcmp(argv[1], "C") != 0 && strcmp(argv[1], "S") !=0))
  {
    printf("Uso: %s <C/S> <comando1> <comando2> ... <comandoN>\n", argv[0]);
    return 1;
  }

  clock_gettime(CLOCK_REALTIME, &t0);
  nComandos = argc - 2;
  if (strcmp(argv[1], "C") == 0) //Concurrente
  {
    for (i=0; i<nComandos; i++)
    {
      pid = fork();
      if (pid == 0) //Proceso Hijo
      {
        if (execlp(argv[i+2], argv[i+2], NULL) == -1)
	{
	  printf("El comando %s no se puede ejecutar. \n", argv[i+2]);
          exit(-1);
	}
      }
    }

    for (i = 0; i < nComandos; i++) //Proceso Padre
    {
      pid = wait(NULL);
    }
  }
  else //Secuencial
  {
    for (i=0; i<nComandos; i++)
    {
      pid = fork();
      if (pid == 0) //Proceso Hijo
      {
        if (execlp(argv[i+2], argv[i+2], NULL) == -1)
        {
           printf("El comando %s no se pudo ejecutar.\n", argv[i+2]);
           exit(-1);
        }
      }
      else wait(NULL);  //Proceso Padre
    }
  }

  clock_gettime(CLOCK_REALTIME, &t1);
  tej = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec)/(double)1e9;
  printf("\n Tej = %1.2f s \n", tej);
  return 0;
}
