#!/bin/bash

# File to store address data
ADDR_FILE="address.txt"

#--------------------------------------------
# CREATE : Create address book if not present
#--------------------------------------------
CREATE() {
    if [ -f "$ADDR_FILE" ]; then
        echo -e "\nFile already exists!"
    else
        touch "$ADDR_FILE"
        echo "ID;Name;Phone" > "$ADDR_FILE"
        echo -e "\nAddress Book Created Successfully!"
    fi
}

#--------------------------------------------
# Validation Functions
#--------------------------------------------
validate_name() {
    [[ "$1" =~ ^[A-Za-z\ ]+$ ]]   # Letters and spaces only
}

validate_phone() {
    [[ "$1" =~ ^[0-9]{10}$ ]]     # Exactly 10 digits
}

#--------------------------------------------
# ADD : Insert a new entry
#--------------------------------------------
ADD() {
    if [ ! -f "$ADDR_FILE" ]; then
        echo -e "\nFile not found! Please create the address book first."
        return
    fi

    # Auto-generate ID
    if [ $(wc -l < "$ADDR_FILE") -le 1 ]; then
        id=1
    else
        id=$(( $(tail -n +2 "$ADDR_FILE" | cut -d';' -f1 | sort -n | tail -1) + 1 ))
    fi

    # Name validation
    while true; do
        echo -e "\nEnter Name:"
        read name
        if validate_name "$name"; then break
        else echo "Invalid Name! Use only letters and spaces."; fi
    done

    # Phone validation
    while true; do
        echo -e "Enter Phone Number (10 digits):"
        read phone
        if validate_phone "$phone"; then
            # Prevent duplicates
            if grep -q ";$phone$" "$ADDR_FILE"; then
                echo "This phone number already exists!"
            else
                break
            fi
        else
            echo "Invalid Phone Number! Try again."
        fi
    done

    # Add entry
    echo "$id;$name;$phone" >> "$ADDR_FILE"
    echo -e "\nEntry Added Successfully!"
}

#--------------------------------------------
# SEARCH : Find a record by Name or Phone
#--------------------------------------------
SEARCH() {
    if [ ! -f "$ADDR_FILE" ]; then
        echo -e "\nAddress Book not found!"
        return
    fi

    echo -e "\nEnter Name or Phone to Search:"
    read key

    grep -i "$key" "$ADDR_FILE" > temp.txt
    if [ -s temp.txt ]; then
        echo -e "\nRecord(s) Found:\n"
        column -t -s ';' temp.txt
    else
        echo -e "\nNo matching record found!"
    fi
    rm -f temp.txt
}

#--------------------------------------------
# REMOVE : Delete record by ID
#--------------------------------------------
REMOVE() {
    if [ ! -f "$ADDR_FILE" ]; then
        echo -e "\nAddress Book not found!"
        return
    fi

    echo -e "\nEnter ID to Remove:"
    read rid

    if grep -q "^$rid;" "$ADDR_FILE"; then
        {
            head -n 1 "$ADDR_FILE"
            grep -v "^$rid;" "$ADDR_FILE" | tail -n +2
        } > temp.txt
        mv temp.txt "$ADDR_FILE"
        echo -e "\nRecord Deleted Successfully!"
    else
        echo -e "\nNo record found with ID: $rid"
    fi
}

#--------------------------------------------
# VIEW : Show all records (optional helper)
#--------------------------------------------
VIEW() {
    if [ ! -f "$ADDR_FILE" ]; then
        echo -e "\nFile not found!"
        return
    fi

    if [ ! -s "$ADDR_FILE" ]; then
        echo -e "\nAddress Book is empty!"
    else
        echo -e "\nAll Records:\n"
        column -t -s ';' "$ADDR_FILE"
    fi
}

#--------------------------------------------
# MENU : Main Program Loop
#--------------------------------------------
while true; do
    echo -e "\n========== Address Book Menu =========="
    echo "CREATE : Create a new address book file"
    echo "ADD    : Add a new entry"
    echo "SEARCH : Search for an entry"
    echo "REMOVE : Delete an entry"
    echo "VIEW   : View all entries"
    echo "EXIT   : Exit the program"
    echo -e "=======================================\n"
    echo "Enter your choice:"
    read choice

    case $choice in
        "CREATE") CREATE ;;
        "ADD") ADD ;;
        "SEARCH") SEARCH ;;
        "REMOVE") REMOVE ;;
        "VIEW") VIEW ;;
        "EXIT") echo -e "\nExiting Address Book..."; break ;;
        *) echo -e "\nInvalid choice! Please try again." ;;
    esac
done
