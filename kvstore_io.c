#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROCFS_MAX_SIZE 65536
#define MESSAGE_SIZE 1024

int load_kvstore(char *filename) {

	FILE *datafp = fopen(filename, "r");
	if (!datafp) {
		perror("ERROR: Could not open data file\n");
		return 1;
	}
	
	char buffer[MESSAGE_SIZE];
	while (fgets(buffer, sizeof(buffer), datafp)) {
		if (buffer[0] == 'T') { // Skip "Total entries: X" line
			continue;
		}

		FILE *procfp = fopen("/proc/kvstore", "w");
		if (!procfp) {
			perror("ERROR: Could not open /proc/kvstore\n");
			fclose(datafp);
			return 1;
		}

		char key[256];
		char value[256];
		
		sscanf(buffer, "FOUND %255s %255s\n", key, value);
		fprintf(procfp, "SET %s %s\n", key, value);
		fclose(procfp);
	}

	fclose(datafp);
	return 0;
}

int save_kvstore(char *filename) {
	FILE *procfp = fopen("/proc/kvstore", "r+");
	if (!procfp) {
		perror("ERROR: Could not open /proc/kvstore\n");
		return 1;
	}
	
	FILE *datafp = fopen(filename, "w");

	fprintf(procfp, "ALL\n");

	char buffer[PROCFS_MAX_SIZE];
	while (fgets(buffer, sizeof(buffer), procfp)) {
		fprintf(datafp, "%s", buffer);
	}

	fclose(procfp);
	fclose(datafp);
	return 0;
}

int main(int argc, char *argv[]) {
	char *filename = "kvstore_data.txt";
	if (argc == 3) {
		filename = argv[2];
	}

	if (argc == 2 || argc == 3) {
		if (strcmp(argv[1], "save") == 0) {
			if (save_kvstore(filename) != 0) {
				perror("Failed to save kvstore\n");
				return 1;
			}
		} else if (strcmp(argv[1], "load") == 0) {
			if (load_kvstore(filename) != 0) {
				perror("Failed to load kvstore\n");
				return 1;
			}
		} else {
			printf("Usage: %s save/load [filename]\n", argv[0]);
			return 1;
		}
	} else {
		printf("Usage: %s save/load [filename]\n", argv[0]);
		return 1;
	}
	

	return 0;
}