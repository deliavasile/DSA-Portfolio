	For exercise 3 i used a queue(header file) because i need to play the songs in the first-in-first-out order by preference(i used 3 different queues for vip, regular, low)
	Methods:
	-add: adds a song in the queue
	-play: plays a song based on the preference and its position in the queue
	-skip: skips a number of seconds; the song can continue or it can stop based on the number of seconds
	-replay: replays a song; uses an auxiliary queue to restore the song history
	-remove: removes a song; uses 3 auxiliary queues in which i move everything from the original queues, except the deleted song, then i swap the queues
	-show: displays each queue
	-history: displays history
	Input: the input file is input.txt with a sample input; the output file is output.txt