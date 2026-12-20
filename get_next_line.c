#include "get_next_line.h"

static char *capture_line(char *buffer)
{
    char *line;
    int i;

    if (ft_strchr(buffer, '\n') == 1)
    {
        i = 0;
        while (buffer[i] != '\n')
            i++;
        line = ft_substr(buffer, 0, i + 1);
    }
    else
        line = malloc((BUFFER_SIZE + 1) * sizeof(char));
        line = buffer;
    return (line);
}

/*static char *capture_remainder(char *buffer)
{
    char *remainder;

    if (ft_strchr(buffer, '\n') == 1)
        //remainder = ft_strchr(buffer, '\n');
    else
        remainder = NULL;
    return (remainder);
}*/

char *get_next_line(int fd)
{
    char *buffer;
    char *line;
    static char *remainder;

    buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
    if (buffer == NULL)
        return (NULL);
    read(fd, buffer, BUFFER_SIZE);
    buffer[BUFFER_SIZE] = '\0';
    line = capture_line(buffer);
    //remainder = capture_remainder(buffer);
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