#include "employee.h"

extern struct json_object *root;


void *delete_thread(void *arg)
{
    struct json_object *employees = (struct json_object *)arg;

    printf("\n[Delete Thread Started]\n");

    if(delete_employee(employees))
    {
        if(json_object_to_file_ext("employee.json",root,JSON_C_TO_STRING_PRETTY) != 0)
        {
            printf("\nError updating JSON file!\n");
        }
        else
           printf("\nJSON file updated successfully.\n");
    }

    printf("[Delete Thread Completed]\n");

    return NULL;
}


void *add_thread(void *arg)
{
    struct json_object *employees = (struct json_object *)arg;

    printf("\n[Add Thread Started]\n");

    if(add_employee(employees))
    {
        if(json_object_to_file_ext("employee.json",root,JSON_C_TO_STRING_PRETTY) != 0)
        {
            printf("\nError updating JSON file!\n");
        }
        else
            printf("\nJSON file updated successfully.\n");
    }

    printf("[Add Thread Completed]\n");

    return NULL;
}


void *update_thread(void *arg)
{
    struct json_object *employees = (struct json_object *)arg;

    printf("\n[Update Thread Started]\n");

    if(modify_employee_data(employees))
    {
        if(json_object_to_file_ext("employee.json",root,JSON_C_TO_STRING_PRETTY) != 0)
        {
            printf("\nError updating JSON file!\n");
        }
        else
            printf("\nJSON file updated successfully.\n");
    }

    printf("[Update Thread Completed]\n");

    return NULL;
}

void *query_thread(void *arg)
{
    struct json_object *employees = (struct json_object *)arg;

    printf("\n[Query Thread Started]\n");

    if (get_employee_data(employees))
        printf("\nEmployee data read successfully\n");
    else
        printf("\nEmployee data read failed.\n");

    printf("[Query Thread Completed]\n");

    return NULL;
}
