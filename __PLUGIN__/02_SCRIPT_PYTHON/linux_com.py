#ce fichier contient le code qui fait communiquer maya et l'executable a l'aide d'un socket

import threading
import maya
import select
import socket
import time
import subprocess
import os.path

def st3DSR1RunUi():
	if len(st3DSR1Command.sockets) == 0:	
		host, port = st3DSR1Command.listenSocket.getsockname()
		subprocess.Popen([os.path.join(get3DSR1Path(), "3D-SR1", "st3dsr1exe"), str(port)])

	while len(st3DSR1Command.sockets) == 0:	
		time.sleep(0.1)

	st3DSR1Command.messageLock.acquire()
	st3DSR1Command.messageQueue["3"] = ("3")
	st3DSR1Command.messageLock.notifyAll()
	st3DSR1Command.messageLock.release()

class st3DSR1JobDispatcher:
	def __init__(self, name, attr):
		self.name = name
		self.attr = attr
		self.cached = None

		self.id = maya.cmds.scriptJob(attributeChange=[self.attr, self.doJob])

	def doJob(self):
		value = maya.cmds.getAttr(self.attr)
		
		shouldSend = value != self.cached

		if shouldSend:
			st3DSR1Command.messageLock.acquire()
			st3DSR1Command.messageQueue[self.name] = (self.name, str(st3DSR1Command.convBool(value)))
			st3DSR1Command.messageLock.notifyAll()
			st3DSR1Command.messageLock.release()

			self.cached = value

	def clearJob(self):
		maya.cmds.scriptJob(kill=self.id)

class st3DSR1JobDispatcherFactoryClass:
	def __init__(self):
		self.__cache__ = {}

	def getJobDispatcher(self, name, attr):
		self.__cache__[name] = st3DSR1JobDispatcher(name, attr)

	def clearJobs(self):
		for j in self.__cache__.values():
			j.clearJob()
		self.__cache__ = {}

st3DSR1JobDispatcherFactory = st3DSR1JobDispatcherFactoryClass()

def _3dsr1_run(code):
	return eval(code)

def _3dsr1_exec(code):
	exec(code)

class st3DSR1CommandThread:
	def messageThread(self):
		while self.threadContinue:
			self.messageLock.acquire()
			
			while len(self.messageQueue.keys()) == 0:
				self.messageLock.wait()
			
			for msg in self.messageQueue.values():
				if len(msg) == 1:
					message = msg
				elif len(msg) == 2:
					message = "2 " + msg[0] + " " + str(msg[1])

				for sock in self.sockets:
					self.writeLine(sock, message)

			self.messageQueue = {}
			self.messageLock.release()

	def convBool(self, val):
		if type(val) is bool:
			if val:
				val = 1
			else:
				val = 0

		return val

	def writeLine(self, sock, data):
		self.writeLock.acquire()
		sock.send(unicode(data + "\n"))
		self.writeLock.release()

	def formatList(self, l):
		result = ""
		i = 0
		while i < len(l):
			result += str(l[i])
			i += 1
			if i != len(l):
				result += "#!#"

		return result

	def handleRequest(self, req):
		split_req = req.split(' ', 1)

		if len(split_req) == 0:
			return False, None, None

		code, param = "", ""

		if len(split_req) >= 1:
			code = split_req[0]

		if len(split_req) == 2:
			param = split_req[1]	

		if code == "0":
			self.licenseAcquired = 0
			self.licenseLock.notifyAll()
			self.licenseLock.release()

		elif code == "1":
			self.licenseAcquired = 1
			self.licenseLock.notifyAll()
			self.licenseLock.release()

		elif code == "2":
			_3dsr1_exec(param)

		elif code == "3":
			maya.utils.executeDeferred(_3dsr1_exec, param)

		elif code == "4":
			guid, param = param.split(' ', 1)
			try:
				return True, self.convBool(maya.utils.executeInMainThreadWithResult(_3dsr1_run, param)), guid
			except:
				return True, None, guid

		elif code == "5":
			guid, param = param.split(' ', 1)
			try:
				return True, self.formatList(maya.utils.executeInMainThreadWithResult(_3dsr1_run, param)), guid
			except:
				return True, "", guid

		elif code == "6":
			maya.utils.executeInMainThreadWithResult(_3dsr1_exec, param)

		return False, None, None

	def __init__(self):
		self.licenseAcquired = None
		self.threadContinue = True

		self.listenSocket = socket.socket(socket.AF_INET, socket.SOCK_STREAM, 0)
		self.listenSocket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
		self.listenSocket.bind(("localhost", 0))
		self.listenSocket.listen(10)

		self.sockets = []
		self.buffers = {}

		self.messageQueue = {}
		self.attr_cache = {}	

		self.messageLock = threading.Condition()
		self.queueLock = threading.Lock()
		self.writeLock = threading.Lock()
		self.licenseLock = threading.Condition()
		self.licenseLock.acquire()

		self.jobThread = threading.Thread(target = self.messageThread)
		self.jobThread.start()

		host, port = self.listenSocket.getsockname()
		subprocess.Popen([os.path.join(get3DSR1Path(), "3D-SR1", "st3dsr1exe"), str(port)])	
	
	def run(self):
		self.licenseLock.acquire()
		while self.threadContinue:
			try:
				readyR, readyW, readyE = select.select([self.listenSocket] + self.sockets, [], [])
				for sock in readyR:
					if sock is self.listenSocket:
						fromSock, fromAddr = self.listenSocket.accept()

						self.sockets.append(fromSock)
						self.buffers[fromSock] = ""
					else:
						data = sock.recv(256)

						if len(data) == 0:
							self.sockets.remove(sock)
							del self.buffers[sock]

							print "closing socket"
							continue

						self.buffers[sock] += data

						index = self.buffers[sock].find("\n")

						while index != -1:
							request = self.buffers[sock][0:index]
							self.buffers[sock] = self.buffers[sock][index + 1:]
							#print "received " + request
							answer = None

							try:
								souldAnswer, answer, guid = self.handleRequest(request)
							except:
								pass

							if souldAnswer:
								#print "answering " + str(answer)
								self.writeLine(sock, "1 " + str(guid) + " " + str(answer))

							index = self.buffers[sock].find("\n")
			except:
				pass



	def waitForLicense(self):
		self.licenseLock.acquire()
		while self.licenseAcquired == None:
			self.licenseLock.wait()
		self.licenseLock.release()
		return self.licenseAcquired
		return 1

	def cleanup(self):
		self.threadContinue = False
		self.listenSocket.close()
		for sock in self.sockets:
			sock.close()

st3DSR1Command = st3DSR1CommandThread()
st3DSR1Command.thread = threading.Thread(target = st3DSR1Command.run)
st3DSR1Command.thread.start()


