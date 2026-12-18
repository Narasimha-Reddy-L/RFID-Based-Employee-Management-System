#include "employee.h"
#include <ctype.h>
#include<stdlib.h>

int add_employee(struct json_object *employees)
{
	char name[50];
	char mobile[20];
	char address[200];
	char email[100];
	
	int age,attendance;
	long int id;
	
	struct json_object *employee;
	struct json_object *employee_details;
	struct json_object *contact_details;

    while(1)
    {

	while(1)
    {
	    id=read_rfid();
	    printf("Enter Employee ID: ");
	    if(!id)
        {
            printf("\nEnter Numbers only.\n");
            while(getchar() != '\n');
            continue;
        }


	    getchar();

        if(!validate_id(id))
        {
            printf("Invalid ID! Enter a positive numbers only!\n");
            continue;
        }
        if(!validate_duplicate_id(employees,id))
        {
            printf("Employee ID already exists! Enter another ID.\n");
            continue;
        }
        printf("Employee ID accepted.\n");
        break;
    }

	while(1)
    {
	    printf("Enter Employee Name: ");
	    fgets(name, sizeof(name), stdin);
	    name[strcspn(name, "\n")] = '\0';

        if(validate_name(name))
        {
            printf("Employee Name accepted\n");
            break;
        }
        else
        {
            printf("Invalid Name! Enter a valid Name using letters and spaces.\n");
        }
    }

    while(1)
    {
	    printf("Enter Employee Age: ");
	    scanf("%d",&age);
        if(validate_age(age))
        {
            printf("Employee age accepted.\n");
            break;
        }
        else
        {
            printf("Invalid age! Enter age between 18 to 100.\n");
        }
    }
	
	/*printf("Enter Attendance (1 = Present, 0 = Absent): ");
    scanf("%d", &attendance);
   
    	if (attendance != 0 && attendance != 1)
    	{
        	printf("Invalid attendance value\n");
        	json_object_put(root);
        	return 1;
    	}*/
    while(1)
    {
    	printf("Enter Mobile Number: ");
    	scanf(" %19s", mobile);

        if(validate_mobile(mobile))
        {
            printf("Mobile Number accepted.\n");
            break;
        }
        else
            printf("Invalid Mobile number! Enter 10 digits number.\n");
    }
	
    //	printf("Enter Email: ");
    //	scanf(" %99s", email);
    	
        getchar();
    	
    	printf("Enter Address: ");
    	fgets(address, sizeof(address), stdin);
    	
    	address[strcspn(address, "\n")] = '\0';

        char c;

        printf("\n___Employee details___\n");

        printf("Employee_ID : %d\n", id);
        printf("Name : %s\n",name);
        printf("Age : %d\n",age);
        printf("Mobile Number : %s\n", mobile);
        printf("Address : %s\n", address);

        printf("\nDo you want to save these details? Y/N/E\n");
        printf("Y - Yes, save employee details\n");
        printf("N - No, enter details again\n");
        printf("E - Exit to main menu\n");

        printf("\nEnter your choice Y/N/E: ");
        scanf("%c",&c);

        switch(c)
        {
            case 'y':
            case 'Y':
                printf("\nEmployee Details Confirmed.\n");

                int i,j=0;
                for(i=0; name[i] != '\0'; i++)
                {
                    if(name[i] != ' ')
                    {
                        email[j++] = tolower((unsigned char)name[i]);
                    }
                }

                strcpy(&email[j],"@maven-silicon.com");
    	        employee = json_object_new_object();
    	
    	        json_object_object_add(employee,"employee_ID",json_object_new_int(id));
    	
    	        employee_details = json_object_new_object();
    	
    	        json_object_object_add(employee_details,"name",json_object_new_string(name));
    	
    	        json_object_object_add(employee_details,"age",json_object_new_int(age));

    	        json_object_object_add(employee_details,"attendance",json_object_new_boolean(attendance));
    	
    	        contact_details = json_object_new_object();
    	
    	        json_object_object_add(contact_details, "Mobile_number", json_object_new_string(mobile));
    	        json_object_object_add(contact_details, "email",json_object_new_string(email));
    	        json_object_object_add(contact_details, "address", json_object_new_string(address));
    	
    	        json_object_object_add(employee_details, "contact_details",contact_details);

    	        json_object_object_add(employee, "employee_details", employee_details);

    	
    	        json_object_array_add(employees, employee);
    	
                printf("\nEmployee Details added sucessfully!\n");
    	
    	        return 1;
                break;

            case 'n':
            case 'N':
                printf("\nPlease enter employee details again.\n");
                continue;

            default:
                 printf("\nReturning to main menu.\n");
                 return 0;
        }
    }  	
}



