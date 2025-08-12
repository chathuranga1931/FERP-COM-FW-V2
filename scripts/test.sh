# Function to clear the screen
clear_screen() {
    tput reset
}

# Function to display the table
display_table() {
    clear_screen
    echo "--------------------------------------------------"
    echo "|   MAC        |   ${mac_array[0]}     |   Description of Item1 |"
    echo "|   NZ1-Type   |   ${Nozzel1_type[0]}  |   Description of Item2 |"
    echo "|   NZ1-Value  |   ${Nozzel1_value[0]} |   Description of Item3 |"
    echo "|   NZ2-Type   |   ${Nozzel2_type[0]}  |   Description of Item2 |"
    echo "|   NZ3-Value  |   ${Nozzel2_value[0]} |   Description of Item3 |"
    echo "--------------------------------------------------"
}