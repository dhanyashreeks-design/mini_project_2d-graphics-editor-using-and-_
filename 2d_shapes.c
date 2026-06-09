/*
Name : Dhanyashree K S
Title : 2D Graphics Editor Using Character Array

Features:
1. Add Shape
2. Delete Shape
3. Modify Shape
4. Display Picture

Shapes Supported:
Rectangle, Line, Triangle, Circle
*/

#include<stdio.h>
#include<string.h>

#define ROWS 20
#define COLS 50
#define MAX 20

struct Shape
{
    char type;
    int x;
    int y;
    int a;
    int b;
};

struct Shape shapes[MAX];
int count=0;

char canvas[ROWS][COLS];
 /* clearing the canvas */
void clearCanvas()
{
    int i,j;

    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            canvas[i][j]='_';
        }
    }
}
/* Display the canvas*/
void displayCanvas()
{
    int i,j;

    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            printf("%c",canvas[i][j]);
        }
        printf("\n");
    }
}
/*For rectangle*/
void drawRectangle(int x,int y,int w,int h)
{
    int i,j;

    for(i=y;i<y+h && i<ROWS;i++)
    {
        for(j=x;j<x+w && j<COLS;j++)
        {
            if(i==y || i==y+h-1 ||
               j==x || j==x+w-1)
            {
                canvas[i][j]='*';
            }
        }
    }
}
/*For line*/
void drawLine(int x,int y,int len)
{
    int i;

    for(i=x;i<x+len && i<COLS;i++)
    {
        canvas[y][i]='*';
    }
}
/*For triangle*/
void drawTriangle(int x,int y,int h)
{
    int i,j;

    for(i=0;i<h;i++)
    {
        for(j=0;j<=i;j++)
        {
            if(y+i<ROWS && x+j<COLS)
            {
                canvas[y+i][x+j]='*';
            }
        }
    }
}
/*For circle*/
void drawCircle(int cx,int cy,int r)
{
    int x,y;

    for(y=0;y<ROWS;y++)
    {
        for(x=0;x<COLS;x++)
        {
            int dx=x-cx;
            int dy=y-cy;

            if(dx*dx + dy*dy <= r*r)
            {
                canvas[y][x]='*';
            }
        }
    }
}
/*modification of the shapes*/
void redraw()
{
    int i;

    clearCanvas();

    for(i=0;i<count;i++)
    {
        if(shapes[i].type=='R')
        {
            drawRectangle(
                shapes[i].x,
                shapes[i].y,
                shapes[i].a,
                shapes[i].b
            );
        }

        else if(shapes[i].type=='L')
        {
            drawLine(
                shapes[i].x,
                shapes[i].y,
                shapes[i].a
            );
        }

        else if(shapes[i].type=='T')
        {
            drawTriangle(
                shapes[i].x,
                shapes[i].y,
                shapes[i].a
            );
        }

        else if(shapes[i].type=='C')
        {
            drawCircle(
                shapes[i].x,
                shapes[i].y,
                shapes[i].a
            );
        }
    }
}
/*add shape*/
void addShape()
{
    int choice;

    printf("\n1.Rectangle");
    printf("\n2.Line");
    printf("\n3.Triangle");
    printf("\n4.Circle");

    printf("\nEnter choice: ");
    scanf("%d",&choice);

    if(choice==1)
    {
        shapes[count].type='R';

        printf("x y width height: ");
        scanf("%d%d%d%d",
              &shapes[count].x,
              &shapes[count].y,
              &shapes[count].a,
              &shapes[count].b);
    }

    else if(choice==2)
    {
        shapes[count].type='L';

        printf("x y length: ");
        scanf("%d%d%d",
              &shapes[count].x,
              &shapes[count].y,
              &shapes[count].a);
    }

    else if(choice==3)
    {
        shapes[count].type='T';

        printf("x y height: ");
        scanf("%d%d%d",
              &shapes[count].x,
              &shapes[count].y,
              &shapes[count].a);
    }

    else if(choice==4)
    {
        shapes[count].type='C';

        printf("center_x center_y radius: ");
        scanf("%d%d%d",
              &shapes[count].x,
              &shapes[count].y,
              &shapes[count].a);
    }

    count++;

    redraw();
}
/*Delete shape*/
void deleteShape()
{
    int id,i;

    printf("Shape number (0-%d): ",count-1);
    scanf("%d",&id);

    if(id>=0 && id<count)
    {
        for(i=id;i<count-1;i++)
        {
            shapes[i]=shapes[i+1];
        }

        count--;

        redraw();
    }
}
/*Modify shape*/
void modifyShape()
{
    int id;

    printf("Shape number: ");
    scanf("%d",&id);

    if(id>=0 && id<count)
    {
        printf("New x y: ");
        scanf("%d%d",
              &shapes[id].x,
              &shapes[id].y);

        redraw();
    }
}
/*main function*/
int main()
{
    int choice;

    clearCanvas();

    do
    {
        printf("\n\n--- GRAPHICS EDITOR ---");
        printf("\n1.Add Shape");
        printf("\n2.Delete Shape");
        printf("\n3.Modify Shape");
        printf("\n4.Display Picture");
        printf("\n5.Exit");

        printf("\nEnter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addShape();
                break;

            case 2:
                deleteShape();
                break;

            case 3:
                modifyShape();
                break;

            case 4:
                displayCanvas();
                break;

            case 5:
                printf("Exiting...");
                break;

            default:
                printf("Invalid Choice");
        }

    }while(choice!=5);

    return 0;
}