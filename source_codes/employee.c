#include "employee.h"

struct json_object *parse_json_file(const char *filename)
{
    struct json_object *root;
    struct json_object *employees;

    root = json_object_from_file(filename);

    if(root == NULL)
    {
        printf("JSON file not found. Creating new JSON file!\n");

        root = json_object_new_object();

        employees = json_object_new_array();

        json_object_object_add(root,"employees",employees);

        if(json_object_to_file_ext(filename,root,JSON_C_TO_STRING_PRETTY) != 0)
        {
            printf("File creating failed!\n");
            json_object_put(root);
            return NULL;
        }
    }
    return root;
}

