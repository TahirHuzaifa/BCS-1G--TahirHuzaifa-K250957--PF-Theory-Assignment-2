#include <stdio.h>
void Update_Sector(int grid[4][4], int row, int col, int bit, int set){
    if (set==1){
        grid[row][col] = grid[row][col] | bit;
    }
    else{
        grid[row][col] = grid[row][col] & ~bit;
    }
    printf("Sector(%d,%d) updated successfully.\n", row, col);
}

void Query_Sector_Status(int grid[4][4], int row, int col, int power, int overload, int maintainance){
    printf("\n---Query Report of Sector(%d,%d)---\n",row,col);
    if ((grid[row][col]&power) != 0){
        printf("Power Status: ON\n");
    }
    else{
        printf("Power Status: OFF\n");
    }
    if ((grid[row][col]&overload) != 0){
        printf("Overloaded Warning: Overloaded\n");
    }
    else{
        printf("Overloaded Warning: Normal\n");
    }
    if ((grid[row][col]&maintainance) != 0){
        printf("Maintenance Required: YES\n");
    }
    else{
        printf("Maintenance Required: NO\n");
    }
    printf("---------------------------------------------\n");
}

void Run_System_Diagnostic(int grid[4][4], int overload, int maintenance){
    int i,j,overloadCount=0,maintenanceCount=0;
    for (i=0;i<4;i++){
        for (j=0;j<4;j++){
            if ((grid[i][j] & overload) != 0){
                overloadCount += 1;
                printf("Sector(%d,%d) is Overloaded\n",i+1,j+1);
            }
            if ((grid[i][j] & maintenance) != 0){
                printf("Sector(%d,%d) requires Maintenance\n",i+1,j+1);
                maintenanceCount += 1;
            }
        }
    }
    printf("\n---System Diagnostic Report---\n");
    printf("%d Sectors are Overloaded\n",overloadCount);
    printf("%d Sectors Require Maintenace\n",maintenanceCount);
    printf("-------------------------------\n");
}

int main(){
    int grid[4][4] = {
        {1,2,1,1},
        {1,1,2,1},
        {1,6,7,1},
        {1,3,1,7}
    };
    int choice,row,col,status,set,bit;
    int power = 1 , overload = 2 , maintenance = 4;
    
   do {
        printf("\n=== IESCO Power Grid Monitoring System ===\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter the coordinates of the sector (row col): ");
            scanf("%d %d",&row,&col);
            printf("Select flag to modify:\n");
            printf("1. Power Status\n");
            printf("2. Overload Warning\n");
            printf("3. Maintenance Required\n");
            printf("Enter choice: ");
            scanf("%d", &status);

            printf("Set (1) or Clear (0): ");
            scanf("%d", &set);

            if (status==1){
                bit = power;
            }
            else if (status==2){
                bit = overload;
            }
            else if (status==3){
                bit = maintenance;
            }
            Update_Sector(grid, row, col, bit,set);
            break;
        
        case 2:
            printf("Enter the coordinates of the sector you want to query (row col): ");
            scanf("%d %d", &row, &col);
            Query_Sector_Status(grid,row,col,power,overload,maintenance);
            break;

        case 3:
            Run_System_Diagnostic(grid,overload,maintenance);
            break;
        case 4:
            printf("The program has exited.");
            break;
        }

   } while (choice!=4);
        
        


    return 0;
}
