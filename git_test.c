#include <stdio.h>

int main(){
    int width, height;
    
    while(1){
        printf("Please enter the map size(ex:5 5): ");

        if(scanf("%d %d", &width, &height) == 2 && width >= 5 && height >= 5){
            printf("OK, the map size is %d * %d.\n", width, height);
            break;
        }else{
            printf("Invalid format or size(min 5 * 5), please try again.\n");
            int ch;
            while((ch =getchar() != '\n' && ch != EOF));
        }
    }

    return 0;
}