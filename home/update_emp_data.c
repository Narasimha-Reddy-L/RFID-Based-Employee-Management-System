#include "employee.h"

int modify_employee_data(struct json_object *employees)
{
    int i, id, count, found =0,ch;
    char mobile[20];
    char address[200];

    struct json_object *employee;
    struct json_object *emp_id;
    struct json_object *emp_details;
    struct json_object *emp_name;
    struct json_object *emp_contact;
    struct json_object *emp_mobile;
    struct json_object *emp_address;

    while(1)
    {
        printf("\nEnter the employee ID to Modify: ");
        if(scanf("%d",&id) != 1)
        {
            printf("\nEnter numbers only.\n");
            while(getchar() != '\n');
            continue;
        }

        getchar();

        if(!validate_id(id))
        {
            printf("\nInvalid ID! Enter positive numbers only!\n");
            continue;
        }
        if(!validate_duplicate_id(employees,id))
        {
            found = 1;
            break;
        }
        printf("\nEmployee ID not found!\n");
    }

    count = json_object_array_length(employees);

    for(i=0; i < count; i++)
    {
        employee = json_object_array_get_idx(employees,i);

        if(json_object_object_get_ex(employee,"employee_ID",&emp_id))
        {
            if(json_object_get_int(emp_id) == id)
            {
                printf("\nEmployee ID found.\n");
                printf("You can modify only Contact number and Address only.\n");
                json_object_object_get_ex(employee,"employee_details",&emp_details);
                json_object_object_get_ex(emp_details,"name",&emp_name);
                json_object_object_get_ex(emp_details,"contact_details",&emp_contact);

                printf("\nChoose Which you want to update.\n");
                printf("1. Update Mobile number\n");
                printf("2. Update Address\n");
                printf("3. Exit(Main mamu)\n");

                while(1)
                {
                    printf("\nEnter your choice: ");
                    scanf("%d",&ch);
                    printf("Employee Name : %s\n",json_object_get_string(emp_name));
                    if(ch == 1)
                    {
                        while(1)
                        {
                            printf("\nEnter new Mobile number: ");
                            scanf("%19s",mobile);

                            if(validate_mobile(mobile))
                            {
                                char cc;
                                printf("\nCheck the enterd number is Correct/Not.\npress Y if correct.\npress N if Not correct.\n\nEnter your choice: ");
                                scanf("%c",&cc);
                                if(cc == 'Y' || cc == 'y')
                                {
                                    printf("\nMobile Number accepted.\n");
                                    json_object_object_add(emp_contact,"Mobile_number",json_object_new_string(mobile));
                                    printf("Employee Moblie number updated successfully.\n");
                                    return 1;
                                }
                            }
                            else
                                printf("Invalid Mobile number! Enter 10 digits number.\n");
                        }

                    }
                    else if(ch == 2)
                    {
                        while(1)
                        {
                            getchar();
                            printf("\nEnter new Address : ");
                            fgets(address, sizeof(address), stdin);
                            address[strcspn(address, "\n")] ='\0';

                            char cc;
                            printf("\nCheck the entered address is correct/not.\n");
                            printf("Press Y if correct.\nPress N if Not correct.\n\nEnter your choice: ");
                            scanf("%c",&cc);

                            if(cc == 'Y' || cc == 'y')
                            {
                                printf("\nAddress accepted.\n");
                                json_object_object_add(emp_contact,"address",json_object_new_string(address));
                                printf("Employee Address updated successfully.\n");
                                return 1;
                            }
                        }
                    }
                    else
                    {
                        return 0;
                    }
                }
            }
        }
    }
}




