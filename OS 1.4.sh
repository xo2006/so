#!/bin/bash

#--------------------------------------------
# Function: TEST_FILE
#--------------------------------------------
TEST_FILE() {
    echo -e "\nEnter filename to check (with extension):"
    read fname

    if [ -f "$fname" ]; then
        echo -e "\n✅ File '$fname' exists in the current directory."
    else
        echo -e "\n❌ File '$fname' does NOT exist!"
    fi
}

#--------------------------------------------
# Function: READ_FILE
#--------------------------------------------
READ_FILE() {
    echo -e "\nEnter filename to read:"
    read fname

    if [ -f "$fname" ]; then
        echo -e "\n------ Contents of $fname ------"
        cat "$fname"
        echo -e "\n--------------------------------"
    else
        echo -e "\n❌ File '$fname' not found!"
    fi
}

#--------------------------------------------
# Function: DELETE_FILE
#--------------------------------------------
DELETE_FILE() {
    echo -e "\nEnter filename to delete:"
    read fname

    if [ -f "$fname" ]; then
        echo -e "\nAre you sure you want to delete '$fname'? (Y/N)"
        read confirm
        if [[ "$confirm" == "Y" || "$confirm" == "y" ]]; then
            rm "$fname"
            echo -e "\n✅ File '$fname' deleted successfully!"
        else
            echo -e "\nOperation cancelled."
        fi
    else
        echo -e "\n❌ File '$fname' not found!"
    fi
}

#--------------------------------------------
# Function: LIST_FILES
#--------------------------------------------
LIST_FILES() {
    echo -e "\nFiles in Current Directory:"
    echo "------------------------------------"
    ls -lh --color=auto
    echo "------------------------------------"
}

#--------------------------------------------
# Function: CREATE_SAMPLE_FILES (Optional)
#--------------------------------------------
CREATE_SAMPLE_FILES() {
    echo -e "\nCreating sample files 'book.txt' and 'test.txt'..."
    echo -e "1. Pro AngularJS\n2. Learning JQuery\n3. PHP Programming" > book.txt
    echo -e "Hello, this is a test file." > test.txt
    echo -e "✅ Sample files created successfully!"
}

#--------------------------------------------
# MENU LOOP
#--------------------------------------------
while true; do
    echo -e "\n=========== FILE MANAGEMENT MENU ==========="
    echo "1) Test if File Exists"
    echo "2) Read a File"
    echo "3) Delete a File"
    echo "4) Display List of Files"
    echo "5) Create Sample Files (optional)"
    echo "6) Exit"
    echo "============================================"
    echo -e "Enter your choice (1-6):"
    read choice

    case $choice in
        1) TEST_FILE ;;
        2) READ_FILE ;;
        3) DELETE_FILE ;;
        4) LIST_FILES ;;
        5) CREATE_SAMPLE_FILES ;;
        6) echo -e "\nExiting File Management Program..."; break ;;
        *) echo -e "\nInvalid choice! Please try again." ;;
    esac
done
