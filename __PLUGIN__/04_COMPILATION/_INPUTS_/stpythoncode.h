#include <cstddef>

/*Cette classe permet d'acceder au code python crypte qui est dans le fichier genera pas le programme java*/

class stPythonCode {
	static char pythonData[];
public:
	static int cipherState[];

	static char* getPythonData() {
		return pythonData;
	}

	static size_t getPythonSize();
};
