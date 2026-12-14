#ifndef STREAMCIPHER_H
#define STREAMCIPHER_H

#define KEY_SIZE 4

/*Cette classe permet de chiffrer les donnees avec le serveur, il existe la meme version en Java*/

#include <cstddef>

class StreamCipher {
	int* _context;

	size_t getNextBlock(size_t id);
	size_t getPrevBlock(size_t id);
public:
	char encodeByte(char b);
	char decodeByte(char b);

	void setContext(int* context);

	StreamCipher();
	StreamCipher(int* context);
	virtual ~StreamCipher();
};

#endif
