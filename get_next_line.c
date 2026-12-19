#include "get_next_line.h"

static char *capture_line(char *buffer)
{
    char *line;
    int i;

    line = NULL;
    if (ft_strchr(buffer, '\n'))
    {
        i = 0;
        while (buffer + i != ft_strchr(buffer, '\n'))
            i++;
        while (i >= 0)
            line[i] = buffer[i];
    }
    else
    {
        line = buffer;
    }
    return (line);
}

static char *capture_remainder(char *buffer)
{
    char *remainder;

    if (ft_strchr(buffer, '\n'))
        remainder = ft_strchr(buffer, '\n');
    else
        remainder = NULL;
    return (remainder);
}

char *get_next_line(int fd)
{
    char *buffer;
    char *line;
    static char *remainder;

    buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
    if (buffer == NULL)
        return (NULL);
    read(fd, buffer, BUFFER_SIZE);
    line = capture_line(buffer);
    remainder = capture_remainder(buffer);
    return (line);
}

int main(){
    int fd;
    char *text;

    fd = open("file.txt", O_RDONLY);
    text = get_next_line(fd);
    printf("%s", text);
    close(fd);
    free(text);
}