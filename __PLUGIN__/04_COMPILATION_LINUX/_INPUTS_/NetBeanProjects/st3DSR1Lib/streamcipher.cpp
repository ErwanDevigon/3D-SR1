#include "streamcipher.h"

/*Retourne l'identifiant du bloc suivant*/
size_t StreamCipher::getNextBlock(size_t id)
{
	if (++id == KEY_SIZE)
	{
		id = 0;
	}

	return id;
}

/*Retourner l'identifiant du bloc precedent*/
size_t StreamCipher::getPrevBlock(size_t id)
{
	if (id == 0)
	{
		id = KEY_SIZE;
	}

	return --id;
}

/*Retourne le prochain octet du flux de chiffrement*/
char StreamCipher::encodeByte(char b)
{
	/*Met les mots de 32 bits du registre d'etat a jour*/
	for (size_t i = 0; i < KEY_SIZE; i++)
	{
		/*incremente le bloc suivant*/
		_context[getNextBlock(i)]++;
		/*bloc actuel = bloc actuel + (bloc suivant xor bloc precedent) */
		_context[i] += (_context[getPrevBlock(i)] >> 24) ^ _context[getNextBlock(i)];
	}

	char result = static_cast<char>(_context[0]) ^ b;

	_context[getNextBlock(0)] += b;

	return result;
}

/*Retourne le prochain octet du flux de chiffrement*/
char StreamCipher::decodeByte(char b)
{
	/*Met les mots de 32 bits du registre d'etat a jour*/
	for (size_t i = 0; i < KEY_SIZE; i++)
	{
		/*incremente le bloc suivant*/
		_context[getNextBlock(i)]++;
		/*bloc actuel = bloc actuel + (bloc suivant xor bloc precedent) */
		_context[i] += (_context[getPrevBlock(i)] >> 24) ^ _context[getNextBlock(i)];
	}

	char result = static_cast<char>(_context[0] ^ b);

	_context[getNextBlock(0)] += result;

	return result;
}

void StreamCipher::setContext(int* context) {
	for (size_t i = 0; i < KEY_SIZE; i++)
		_context[i] = context[i];
}

StreamCipher::StreamCipher() {
	_context = new int[KEY_SIZE];
	_context[0] = 0x5454e;
	_context[1] = 0x523cb;
	_context[2] = 0x9d52d;
	_context[3] = 0xe4e4e4e4;
}

StreamCipher::StreamCipher(int* context) {
	_context = new int[KEY_SIZE];
	
	setContext(context);
}

StreamCipher::~StreamCipher() {
	delete[] _context;
}