	For exercise 1 I used a stack because it fits for the redo/undo functionality.
	Methods:
	-insert_text(ex. insert 0 article): inserts at position 0 the string "article"; adds the operation in undo stack
	-delete text(ex. delete 1 2): deletes the first 2 characters starting from position 1; adds the operation in undo stack
	-undo: undo the last operation; remove it from undo stack and add it to the redo stack
	-redo: redo the last operation; remove it from redo stack and add it to the undo stack
	Input example:
	input ex
        insert 0 Article
        delete 1 2
        undo
        redo
	Output:
	article
	aicle
	article
	aicle