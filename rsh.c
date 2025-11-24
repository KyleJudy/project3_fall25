#include <stdio.h>
#include <stdlib.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>

#define N 12

extern char **environ;

char *allowed[N] = {"cp","touch","mkdir","ls","pwd","cat","grep","chmod","diff","cd","exit","help"};

int isAllowed(const char*cmd) {
	// return 1 if cmd is one of the allowed commands
	// return 0 otherwise
	
   // TODO: Check if functioning
   int isallowed = 0;
   for ( int i = 0; i < 11; i++ ) {
      if ( strcmp(cmd, allowed[i]) == 0 ) {
         isallowed = 1;
      }
   }

	return isallowed;
}

int main() {

   // TODO
   // Add variables as needed

   char* cwd = "/"; // Set current working directory to root
   // If $HOME is set in the environment, set it as default directory.
   if ( getenv("HOME") != NULL ) {
      cwd = getenv("HOME");
   }
   // Even better, if $PWD is set, use that as current dir.
   if ( getenv("PWD") != NULL ) {
      cwd = getenv("PWD");
   }
   chdir(cwd);
   char line[256];

   while (1) {
      fprintf(stderr,"rsh>");
      if (fgets(line,256,stdin)==NULL) continue;
      if (strcmp(line,"\n")==0) continue;
      line[strlen(line)-1]='\0';

      // TODO
      // Add code to spawn processes for the first 9 commands
      // And add code to execute cd, exit, help commands
      // Use the example provided in myspawn.c

      char* cmd = strtok(line, " ");
      if ( strcmp(cmd, "help") == 0 ) {
         printf("The allowed commands are:\n1: cp\n2: touch\n3: mkdir\n4: ls\n5: pwd\n6: cat\n7: grep\n8: chmod\n9: diff\n10: cd\n11: exit\n12: help\n");
         continue;
      }
      if ( isAllowed(cmd) ) {
         // We need to check if this is a command we support internally
         if ( strcmp(cmd, "exit") == 0 ) return 0;
         if ( strcmp(cmd, "cd") == 0 ) {
            char* directory = strtok(NULL, " ");
            if ( strtok(NULL, " ") != NULL ) {
               printf("-rsh: cd: too many arguments\n");
               continue;
            }
            char* trueDir = cwd;
            if ( directory[0] != '/' ) {
               strcat(trueDir, "/");
               strcat(trueDir, directory);
            }
            if ( strcmp(directory, ".") == 0 ) continue;
            if ( access(trueDir, F_OK) == 0 ) {
               setenv("PWD", trueDir, 1);
               chdir(trueDir);
               cwd = trueDir;
            } else {
               printf("-rsh: cd: directory does not exist\n");
            }
            continue; // do cd things
         }
         int pid = fork(); // Time to fork!
         if ( pid == -1 ) { printf("Command failed, bozo!\n"); return 1; }
         else if ( pid == 0 ) {
            char** args = (char**) malloc(1024 * sizeof(char*));
            for (int i = 0; i < 1024; i++) {
               args[i] = (char*) malloc(1024);
            }
            // I've allocated a whole megabyte for this. better pay off.
            char* nextArg = cmd;
            int argPointer = 0;
            while ( nextArg != NULL ) {
               args[argPointer] = nextArg;
               argPointer++;
               nextArg = strtok(NULL, " ");
            }
            /* for ( int i = 0; i < argPointer; i++ ) {
               printf("args[%d] = '%s'\n", i, args[i]);
            } */
            args[argPointer] = NULL;
            if ( strcmp(cmd, "ls") == 0 && argPointer == 1 ) {
               args[argPointer] = "./";
               args[argPointer + 1] = NULL;
            }
            execvp(cmd, args); // Else, we have an allowed command and we should
                               // just run it.
            free(args);
         }
         wait(NULL);
      } else {
         printf("NOT ALLOWED!\n");
      }
   }
   return 0;
}
