#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "contact.h"

int validate_mail_id(AddressBook *addressBook,char* email)
   {
	    int after=1,before=1;

	    char *at=strchr(email,'@');
        if(at == NULL)
	       {
		        printf("Error:email must contain @\n");
	
	            return 0;

	        }
	
        char *dotcom = strstr(email,".com");

        if(dotcom == NULL)
           {
	            printf("Error:email must contain .com\n");

                return 0;

            }

        int len=strlen(email);
        int dotcom_len=strlen(".com");
	     
	    if(len-(dotcom - email) != dotcom_len)
	       {
		        printf("Error:email should end with .com \n");
	            return 0;
	        }

	     
        if(!after)
            {

                printf("Error:email should contain alphanumeric character after @\n");
                return 0;
            }


        for(int i=0;i<addressBook->contactCount;i++)
           {
			    if(strcmp(addressBook->contacts[i].email,email)==0)

                   {
                        printf("Error:this email is already exist\n");
				        return 0;

                    }


                             


            }
        for(int i=0;i<len;i++)

	       {
		        if(isupper(email[i]))
                   {
			                printf("Error:email should not contain upper case\n");

                            return 0;

		            }
	        }


	     

	    for(char *p=email;p<at;p++)
	       {
		        if(isalnum(*p))
		           {
			            before=1;
			            break;
		            }
	        }

		if(!before)
		   {

			    printf("Error:email should contain alphanumeric character before @\n");
			    return 0;
		    }



		for(char *p=at+1;p<dotcom;p++)
		   {
			      
			    if(isalnum(*p))
                   {
                        after=1;
                        break;
                    }
            }

        if(!after)
           {
                printf("Error:email should contain alphanumeric character after @\n");
                return 0;
            }



        
		return 1; //if all condition passed




}


