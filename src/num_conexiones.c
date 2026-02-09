//num_conexiones.c

#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

int main(int argc, const char *argv[])
{

  int i, pfd1[2], pfd2[2], pid1, pid2, nConexion;
  char buffer[1024]; //El tamaño de una línea de texto

  if (argc < 2)
  {
    printf("Uso: %s <nom_usuario1> <nom_usuario2> ... <nom_usuarioN>\n", argv[0]);
    return 1;
  }

  for (i=1; i<argc; i++)
  {
    //Crear tuberías
    if (pipe(pfd1) == -1) return 1;
    if (pipe(pfd2) == -1) return 1;

    pid1 = fork();
    if (pid1 == 0) //Primer proceso hijo
    {
      close(pfd1[0]); close(pfd2[0]); close(pfd2[1]);
      dup2(pfd1[1], STDOUT_FILENO);
      close(pfd1[1]);
      execlp("last", "last", NULL);
    }

    pid2 = fork();
    if (pid2 == 0) //Segundo proceso hijo
    {
      close(pfd1[1]); close(pfd2[0]);
      dup2(pfd1[0], STDIN_FILENO); //Redirigir entrada estándar
      dup2(pfd2[1], STDOUT_FILENO); //Redirigir salida estándar
      close(pfd1[0]); close(pfd2[1]);
      execlp("grep", "grep", argv[i], NULL);
    }

    //Proceso Padre
    close(pfd1[0]); close(pfd1[1]); close(pfd2[1]);
    dup2(pfd2[0], STDIN_FILENO); //Redirigir entrada estándar
    close(pfd2[0]);
    nConexion = 0;
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) nConexion++;
    printf("Usuario %s: %d conexiones.\n", argv[i], nConexion);


    //Esperar a que acaben los procesos hijos
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

  }
  return 0;
}
