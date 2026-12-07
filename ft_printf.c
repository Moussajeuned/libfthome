#include "ft_printf.h"


int     ft_formats(va_list args, const char format)
{
    char c; 
    
    if(format == 'c')
    {
        c = va_arg(args, int);
        write(1, &c, 1);
        return 1;
    }
    else if(format == '%')
    {
        write(1, "%", 1);
        return (1);
    }
    else if(format == 's')
    {
        int     i;

        i = 0;
        char *str = va_arg(args, char *);
        if(str == NULL)
        {
            write(1, "(null)", 6);
            return (6);
        }
        while(str[i] != '\0')
        {
            write(1, &str[i], 1);
            i++;
        }
        return (i); 
    }
    return (0);
}
int     ft_printf(const char *format, ...)
{
    if(format == NULL)
    {
        return (-1);
    }

    int     i;
    int     count;

    i = 0;
    count = 0;
    va_list     args;

    va_start(args, format);

    while(format[i] != '\0')
    {
        if(format[i] == '%')
        {
            count = count + ft_formats(args, format[i + 1]);
            i++;
        }
        else
        {
            write(1, &format[i], 1);
            count++;
        }
        i++;
    }
    va_end(args);
    
    return(count);
}