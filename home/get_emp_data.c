#include "employee.h"

int get_employee_data(struct json_object *employees)
{
    int i, found=0;
    long int id;

    struct json_object *employee;
    struct json_object *emp_id;
    struct json_object *emp_details;
    struct json_object *emp_name;
    struct json_object *emp_age;
    struct json_object *emp_contact;
    struct json_object *emp_mobile;
    struct json_object *emp_mail;
    struct json_object *emp_address;

    while(1)
    {
	id=read_rfid();
        printf("Tap the employee ID card to Check: ");
        if(!id)
        {
            printf("\nId not accepted! please tap correct id card.\n");
            continue;
        }

        getchar();

        if(!validate_id(id))
        {
            printf("Inavlid ID! Enter a positive numbers only!\n");
            continue;
        }
        if(!validate_duplicate_id(employees,id))
        {
            printf("\nEmployee ID found.\n");
            break;
        }
        printf("\nEmployee ID not found!\n");
    }
        

    for(i=0; i < json_object_array_length(employees); i++)
    {
        employee = json_object_array_get_idx(employees,i);

        if(json_object_object_get_ex(employee, "employee_ID", &emp_id))
        {
            if(json_object_get_int(emp_id) == id)
            {
                json_object_object_get_ex(employee,"employee_details",&emp_details);
                json_object_object_get_ex(emp_details,"name",&emp_name);
                json_object_object_get_ex(emp_details,"age",&emp_age);

                json_object_object_get_ex(emp_details,"contact_details",&emp_contact);
                json_object_object_get_ex(emp_contact,"Mobile_number",&emp_mobile);
                json_object_object_get_ex(emp_contact,"email",&emp_mail);
                json_object_object_get_ex(emp_contact,"address",&emp_address);
                found = 1;
                break;
            }
        }
    }

    if(found)
    {
        printf("\n_____Employee Details_____\n");
        printf("Employee ID : %d\n", json_object_get_int(emp_id));
        printf("Name        : %s\n", json_object_get_string(emp_name));
        printf("Age         : %d\n", json_object_get_int(emp_age));
        printf("Mobile      : %s\n", json_object_get_string(emp_mobile));
        printf("Email       : %s\n", json_object_get_string(emp_mail));
        printf("Address     : %s\n", json_object_get_string(emp_address));
        return 1;
    }
    else
    {
        printf("\nEmployee details read failed!\n");
        return 0;
    }
    return 0;
}


