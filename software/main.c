// include the c and hal files that we need in main()
#include <string.h>
#include "sys/alt_stdio.h"
#include "alt_types.h"

// these includes allow us to perform a quick sanity check that the system was properly assembled in SOPC Builder
#include "system.h"
#include "inc/system_validation.h"

// all helper routine includes are condensed into this one file for neatness
#include "inc/main_includes.h"

#define MAX_COUNT 0xFF  // count in 8 bits, so LEDR7 to LEDR0 show the value (led_pio itself is 10 bits wide)

// read one line from the console and return its only character
// returns 0 if the line is empty or has more than one character, so the
// reader never gets out of step with the Enter key
static char read_command(void)
{
  int c;
  char command = 0;
  int length = 0;

  while((c = alt_getchar()) != '\n')
  {
    if(c < 0 || c == '\r')     // no character yet, or a CR sent before the LF
      continue;
    command = (char)c;
    length++;
  }

  return (length == 1) ? command : 0;
}

// add the step to the count and stop at 0 or MAX_COUNT instead of wrapping around
static alt_u8 next_count(alt_u8 count, int step)
{
  int next = count + step;

  if(next > MAX_COUNT)
    next = MAX_COUNT;
  if(next < 0)
    next = 0;

  return (alt_u8)next;
}

// the main() application routine
int main(void)
{
  // declare the local variables need in main()
  alt_u8 binary_count;
  char input;
  int dir;
  
  // announce that we're running on STDOUT
  alt_printf("\nled_control program starting...\n\n");
  alt_printf ("CONGRATULATIONS!  You have successfully compiled a Nios II project!\n");

  // initialize some peripherals and helper routines
  alarm_init();           // see src/alarm_util.c
  
  // start an infinite loop

  while(1) {

    alt_printf("\nPress 'u' to count up\n");
    alt_printf("Press 'd' to count down\n");
    alt_printf("Press '3' to count by threes\n");
    input = read_command();
    if (input)
        alt_printf("You selected: '%c'\n",input);

    if (input == 'u') {
        dir = 1;
    	binary_count = 0;
        alt_printf(" -  counting up by 1\n");
    }
    else if (input == 'd') {
        dir = -1;
    	binary_count = MAX_COUNT;
        alt_printf(" -  counting down by 1\n");
    }
    else if (input == '3') {
        dir = 3;
    	binary_count = 0;
        alt_printf(" -  counting up by 3\n");
    }
    else {
        // leave the LEDs alone and go back to the prompt
        alt_printf("INVALID ENTRY: type u, d or 3, then press Enter\n");
        continue;
    }

    // initialize the line wrap count variable
    PRINT_STDIO_WRAP_COUNT = 0;

    // start on a fresh delay period so the first value is shown for a full one
    delay_sync();                                   // see src/delay_wait.c

    // print the binary count out the STDOUT
    print_binary_count_stdio(binary_count);         // see src/jtag_uart_util.c

    // update the red led display with the binary count
    update_led(binary_count);                      // see src/led_util.c

    // wait for the delay period
    delay_wait();                                   // see src/delay_wait.c

    // count until we reach all the maximum count
    while( (binary_count < MAX_COUNT && dir > 0) || (binary_count > 0 && dir < 0) )
    {
        // move the binary counter by one step
        binary_count = next_count(binary_count, dir);

        // print the binary count out the STDOUT
        print_binary_count_stdio(binary_count);         // see src/jtag_uart_util.c
            
        // update the red led display with the binary count
        update_led(binary_count);                      // see src/led_util.c
    
        // wait for the delay period
        delay_wait();                                   // see src/delay_wait.c
    }
    // announce loop completion on STDOUT and the UART
    alt_printf("\n\n LED control program completed its loop ...\n\n");

    // wait for the delay period
    delay_wait();                                   // see src/delay_wait.c
        
  }
    
  // we should never get to this point
  return(0);
}
