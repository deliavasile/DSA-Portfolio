	For exercise 2 I used a linked list(header file) because it helps me to manage the patients that i need to move, add or discharge, this data structure being useful for flexible and resizable data organization.
	Methods:
	-admitPatient: adds patient at the end of the list; adds a new ward if needed
	-dischargePatient: removes a patient from the list; deletes a ward if needed and moves other patients if needed
	-transferPatient: transfers a patient to another bed; moves other patients if needed
	-displaySystem: displays all the patients info and their wards
	-getPatientInfo: displays a patient's info
	The testing is done in the main function