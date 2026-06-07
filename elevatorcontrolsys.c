#include <REG51.H>

/* ------------ GLOBALS ------------ */

unsigned char current_floor = 0;
unsigned char target_floor = 0;
bit busy = 0;

int motor_steps_per_floor = 10;

/* ------------ DELAY ------------ */

void delay(unsigned int c)
{
    unsigned int i,j;

    for(i=0;i<c;i++)
    {
        for(j=0;j<1200;j++);
    }
}

/* ------------ DISPLAY FLOOR ------------ */

void update_display()
{
    P2 = current_floor;
}

/* ------------ DOOR ------------ */

void door_open()
{
    /* Optional door motor output */

    delay(500);
}

void door_close()
{
    delay(500);
}

/* ------------ MOTOR ------------ */

void step_up()
{
    P3 = 0x01;
    delay(2);

    P3 = 0x02;
    delay(2);

    P3 = 0x04;
    delay(2);

    P3 = 0x08;
    delay(2);
}

void step_down()
{
    P3 = 0x08;
    delay(2);

    P3 = 0x04;
    delay(2);

    P3 = 0x02;
    delay(2);

    P3 = 0x01;
    delay(2);
}

/* ------------ MOVE ONE FLOOR ------------ */

void move_one_floor_up()
{
    int i;

    for(i=0;i<motor_steps_per_floor;i++)
    {
        step_up();
    }

    if(current_floor < 5)
    {
        current_floor++;
    }

    update_display();
}

void move_one_floor_down()
{
    int i;

    for(i=0;i<motor_steps_per_floor;i++)
    {
        step_down();
    }

    if(current_floor > 0)
    {
        current_floor--;
    }

    update_display();
}

/* ------------ ELEVATOR SERVICE ------------ */

void serve_request()
{
    while(current_floor != target_floor)
    {
        if(target_floor > current_floor)
        {
            move_one_floor_up();
        }
        else
        {
            move_one_floor_down();
        }
    }

    door_open();

    delay(1000);

    door_close();

    busy = 0;
}

/* ------------ BUTTON READ ------------ */

signed char get_floor_request()
{
    if(P0 & 0x01) return 0;
    if(P0 & 0x02) return 1;
    if(P0 & 0x04) return 2;
    if(P0 & 0x08) return 3;
    if(P0 & 0x10) return 4;
    if(P0 & 0x20) return 5;

    return -1;
}

/* ------------ MAIN ------------ */

void main()
{
    signed char request;

    P0 = 0xFF;

    current_floor = 0;
    target_floor = 0;

    update_display();

    while(1)
    {
        if(!busy)
        {
            request = get_floor_request();

            if(request >= 0)
            {
                delay(20);

                if(get_floor_request() == request)
                {
                    target_floor = request;
                    busy = 1;

                    while(get_floor_request() != -1);

                    serve_request();
                }
            }
        }
    }
}