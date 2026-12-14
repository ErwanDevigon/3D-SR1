# Copyright (C) 2009-2026 Erwan Devigon
# (formerly SARL Supamonks)
#
# SPDX-License-Identifier: MIT



#Chiffre les 3 scripts python pour les inclure dans le plug c++
#En sortie on a un fichier cpp qui contient la cle et des fichiers chiffres sous le forme d'un tableau d'octets

#Pour chiffrer les fichiers on utilise un flux de chiffrement

import os
import random

#c'est le registre d'etat qui est modifie a chaque fois que l'on demande un nouvel octet
#il est initialise a depart par generateRandomKey()
key_size = 4
_cipher_state = [0] * key_size

#ces fonctions permettent de parcourir le registre d'etat

#retourne l'identifiant du bloc suivant
def getNextBlock(i):
	i += 1
	if (i == key_size):
		i = 0
		
	return i

#retourne l'identifiant du bloc precedent	
def getPrevBlock(i):
	if (id == 0):
		i = key_size
		
	i -= 1
	
	return i
	
def base_add(i, j):
	for k in range(0, 32):
		z = i & j
		i = (i ^ j)  % 2 ** 32
		j = (z << 1) % 2 ** 32
		
	return i
	
def conv_signed(i):
	while i <= 0:
		i += 2**32
		
	j = i % 2 ** 32
	#if j > 2**31:
	#	return j - 2**32
	#else:
	return j
		
def conv_signed_b(i):
	while i <= 0:
		i += 2**32
		
	j = i % 2 ** 8
	if j > 2**7:
		j -= 2**8

	
	while j <= 0:
		j += 2**32
		
	return j
		
		
#retourne le prochain octet du flux chiffrage
def encodeByte(context, b):
	#met les mots de 32 bits du registre d'etat a jour
        for i in range(0, key_size):
                #fait une incrementation du bloc suivant modulo 2**32
                context[getNextBlock(i)] = conv_signed(context[getNextBlock(i)] + 1)
                #bloc actuel = bloc suivant + (bloc suivant xor bloc precedent)
                context[i] = conv_signed(context[i] + ((conv_signed(context[getPrevBlock(i)]) >> 24) ^ conv_signed(context[getNextBlock(i)])))
	
	result = (context[0] ^ b) % 2**8
	context[getNextBlock(0)] = conv_signed(context[getNextBlock(0)] + conv_signed_b(b))
        #retourne l'octet
        return result
        
#retourne le prochain octet du flux chiffrage
def decodeByte(context, b):
	#met les mots de 32 bits du registre d'etat a jour
        for i in range(0, key_size):
                #fait une incrementation du bloc suivant modulo 2**32
                context[getNextBlock(i)] = conv_signed(context[getNextBlock(i)] + 1)
                #bloc actuel = bloc suivant + (bloc suivant xor bloc precedent)
                context[i] = conv_signed(context[i] + ((context[getPrevBlock(i)] >> 24) ^ context[getNextBlock(i)]))

		
        result = conv_signed_b(context[0] ^ b)
	context[getNextBlock(0)] = conv_signed(context[getNextBlock(0)] + result)
	        #retourne l'octet
        return result
	
#chiffre un fichier f et retourne chaque caractere sous forme d'un tableau de int
def encodeFile(f):
	result = []
	while True:
		data = f.read(1);
		
		#si on est a la fin du fichier on sort de la boucle
		if len(data) == 0:
			break
		
		#chiffre l'octet lu
		result += [encodeByte(_cipher_state, ord(data[0]))]
		
	return result
	
#genere la clee de chiffrage
def generateRandomKey():
	#genere des nombres aleatoires sur 32 bits
        for i in range(0, key_size):
                _cipher_state[i] = random.randint(0, 2**32 - 1)


random.seed()
generateRandomKey()

#liste des fichiers qui vont etre charges    
fin1 = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "02_SCRIPT_PYTHON", "stereo_rig-v5h.py"))
fin2 = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "02_SCRIPT_PYTHON", "Create_Delete_3DSR1rig-v5j.py"))
#fin3 = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "02_SCRIPT_PYTHON", "Interface_simple.py"))

#fichier d'exportation
fout = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "04_COMPILATION", "_INPUTS_", "stpythoncode.cpp"), "w")

fout.write("#include \"stpythoncode.h\"\n\n")

fout.write("stPythonCode c;\n\n");

#ecrit le clee de chiffrage de cpp
fout.write("int stPythonCode::cipherState[] = {")
for i in range(0, key_size - 1):
        fout.write(str(_cipher_state[i]) + ", ")

fout.write(str(_cipher_state[key_size - 1]) + "};\n")

#encode les fichiers
output = []
output += encodeFile(fin1)
output += encodeFile(fin2)
#output += encodeFile(fin3)
output += [0]

fout.write("char stPythonCode::pythonData[] = {\n")

#ecrit le contenu du fichier cpp

i = 0
line = 0
while i != len(output):
	if output[i] >= 128:
		fout.write(str(output[i] - 256))	
	else:
        	fout.write(str(output[i]))
        
        if i != len(output) - 1:
        	fout.write(",")
        	
        #n'ecrit pas plus de 15 caracteres par ligne
        if line == 15:
        	fout.write("\n")
        	line = 0
        
        line += 1
        i += 1
		

fout.write("};\n\n")

fout.write("size_t stPythonCode::getPythonSize() {\n")
fout.write("return ")
fout.write(hex(len(output)))
fout.write(";\n}\n\n")


    
fout.close();
#fin3.close()
fin2.close()
fin1.close()

