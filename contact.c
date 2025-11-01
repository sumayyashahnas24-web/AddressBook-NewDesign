#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) 

{
    if(addressBook->contactCount == 0)
        {
	        printf("No contacts available");
	        return;

        }	

    printf("--------------------------------------------------------------------------\n");
    printf("%-6s\t %-20s\t %-15s\t %-25s\n","sl.no","Name","Phone Number","E-mail");
    printf("--------------------------------------------------------------------------\n");
	for(int i=0;i<addressBook->contactCount;i++)
        {
	        printf("%-6d\t %-20s\t %-15s\t %-25s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);

	    }
            printf("--------------------------------------------------------------------------\n");
    // Sort contacts based on the chosen criteria
    
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	int i=addressBook->contactCount;
	
	printf("Enter the name:");
	scanf(" %[^\n]",addressBook->contacts[i].name);
        
	getchar();
	char phone[20];
  do
    {

	  printf("Enter the phone number:");
	  scanf("%s",phone);

	  if(! validate_ph_no(addressBook,phone))

		{
			printf("invalid phone number!cannot be saved\n");

		}
			
    }
        while(! validate_ph_no(addressBook,phone));

	strcpy(addressBook->contacts[i].phone,phone);


    char email[100];

     do{
	        printf("Enter the email id:");
	        scanf(" %[^\n]",email);

		    if(! validate_mail_id(addressBook,email))

                {
                    printf("invalid email id!cannot be saved\n");

                }
						

	    }
	while(! validate_mail_id(addressBook,email));

		    strcpy(addressBook->contacts[i].email,email);

	

	addressBook->contactCount++;

    printf("Contact added successfully");


	/* Define the logic to create a Contacts */
}

int searchContact(AddressBook *addressBook) 
{
        char input[100];
        int matchcount=0, choice;
        int match[100];
         
	 
        printf("1.search by name\n2.search by phone number\n3.search by email\n4.Exit\n");
        printf("Enter the choice(1\2\3\4):");
        scanf("%d",&choice);
        
      switch(choice)
    {
	        case 1: printf("Enter the name:");
		            scanf(" %[^\n]",input);
		            for(int i=0;i<addressBook->contactCount;i++)
		            {
			           if(strcmp(input,addressBook->contacts[i].name)==0)
			    
	                    {
                            match[matchcount++]=i;
	            
			   
	                    }

		            }


			        break;
	 

	        case 2: printf("Enter the phone number:");
                    scanf(" %[^\n]",input);

                    for(int i=0;i<addressBook->contactCount;i++)
                   {
                        if(strcmp(input,addressBook->contacts[i].phone)==0) 

                            { 

                                match[matchcount++]=i;
						    }        
				     
	            
                              
                    }

				        break;
         
	        case 3: printf("Enter the email:");
                    scanf(" %[^\n]",input);
                    for(int i=0;i<addressBook->contactCount;i++)
                       {
                             
			            if(strcmp(input,addressBook->contacts[i].email)==0)  
                             
                            {
                                match[matchcount++]=i;
                                
             
			                }	
				     


                        }
		                        break;

            case 4: printf("Exiting");
                    return -1;
    }
                
         
		    if(matchcount == 0)
		        {

			        printf("No contacts found");
                    return -1;

		        }

		    else if(matchcount == 1 )
		       {
			        int i = match[0];

		         //printf("\nSingle contact found:\n");
                    printf("----------------------------------------------------------------------------\n");
                    printf("%-6s\t %-20s\t %-15s\t %-25s\n","sl.no","Name","Phone Number","E-mail");
                    printf("----------------------------------------------------------------------------\n");
        
                {
                    printf("%-6d\t %-20s\t %-15s\t %-25s\n",1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
  
                }
                    printf("----------------------------------------------------------------------------\n");
                          
			        return i;
		        }
                    
    

             else if (matchcount>1)
                   {
                        printf("\n%d contacts matched your search\n",matchcount);
			
                             
			    

                        printf("----------------------------------------------------------------------------\n");
                        printf("%-6s\t %-20s\t %-15s\t %-25s\n","sl.no","Name","Phone Number","E-mail");
                        printf("----------------------------------------------------------------------------\n");
      
                         for(int k=0;k< matchcount;k++)
                           {
      
                               printf("\n%-6d\t %-20s\t %-15s\t %-25s\n",k+1,addressBook->contacts[match[k]].name,
			                          addressBook->contacts[match[k]].phone,
		                            	addressBook->contacts[match[k]].email);

         
                               printf("----------------------------------------------------------------------------\n");
				    
			                }                     
         
                  
                               int select;
                        	   printf("select the number (1-%d) ",matchcount);
	                           scanf("%d",&select);

	                           if(select >=1 && select <= matchcount)

		                       return match[select-1];

		     

		            }
}
               
      


    /* Define the logic for search */




void editContact(AddressBook *addressBook)
{
    int i =  searchContact(addressBook);
           
                                                         
	if(i == -1)
        return;              
	
    char new_name[100];
	int edit;
	int valid=0;

	do

        {
		    printf("\nWhich one you need to edit\n1.Name\n2.Number\n3.Email\n4.Exit\n");
		    scanf("%d",&edit);

		    switch(edit)
		       {
			    case 1:
				    {
			            printf("Enter the new name:");
			            scanf(" %[^\n]",new_name);

			     
			      
			            strcpy(addressBook->contacts[i].name,new_name);
			            printf("Name updated successfully");
			       
			            break;
			        }
			       


			    case 2:
			        { 
			            char new_phone[20];
                        int valid = 0;
                         do{
			                   printf("Enter the new number:");
                               scanf(" %[^\n]",new_phone);

			                   if(! validate_ph_no(addressBook,new_phone))

                                {
                                   printf("invalid phone number!cannot be saved\n");

                                }

                              else
                                {
			                     strcpy(addressBook->contacts[i].phone,new_phone);
                                 printf("Phone number updated successfully");
			                     valid=1;
                                }
			                }
                              while(!valid);
                               

				              break;
			        }
			    case 3:
			        {
					    char new_email[50];
                        int valid = 0;
                        do {			       
			                   printf("Enter the email");
                               scanf(" %[^\n]",new_email);
			       

			                   if(! validate_mail_id(addressBook,new_email))
                
                                {
                                    printf("invalid email id!cannot be saved");

                                }

				                else
				
                                {
                                 strcpy(addressBook->contacts[i].email,new_email);
                                 printf("Email updated successfully");
			                     valid=1;
			                    }
			        	    }
			            while(!valid);
			            break;
				    }
			    case 4: printf("Exiting");
			            return;

		        default:printf("Invalid option!Try again\n");

		        }

        }
	while(edit!=4);
		
			    
	           printf("\nUpdated contact details:\n");

	           printf("%s\t%s\t%s\t%s\n","Sl.no","Name","Phone","Email");
	           printf("%d\t%s\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);		   		  						      		
}
void deleteContact(AddressBook *addressBook)
{

	int i =  searchContact(addressBook);

        if(i == -1)
	        {

                return;
	        }
                //logic which one to  delete if multiple contacts found
	
     

	            //confirm deletion
	 
	char confirm;

	printf("Are you sure want to delete this contact(y/n)?");

	scanf(" %c",&confirm);

	if(confirm == 'Y' || confirm == 'y')
	    {
	        for(int x=i;x<addressBook->contactCount-1;x++)
	            {
		           strcpy(addressBook->contacts[x].name,addressBook->contacts[x + 1].name);
                   strcpy(addressBook->contacts[x].phone,addressBook->contacts[x + 1].phone); 
                   strcpy(addressBook->contacts[x].email,addressBook->contacts[x + 1].email);
	            }
	        addressBook->contactCount--;

	        printf("The contact deleted successfully\n");
	    }
	else if(confirm == 'N' || confirm == 'n')

		    printf("Deletion cancelled");
}	 

	/* Define the logic for deletecontact */

