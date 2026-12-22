#include "get_next_line.h"

static char *capture_line(char *buffer)
{
    char *line;
    int i;

    i = ft_strchr(buffer, '\n');
    if (i >= 0)
        line = ft_substr(buffer, 0, i + 1);
    /*else
    {
        line = malloc((BUFFER_SIZE + 1) * sizeof(char));
        if (!line)
            return (NULL);
        line = buffer;
    }*/
    return (line);
}

static char *capture_remainder(char *buffer)
{
    char *remainder;
    int i;

    i = ft_strchr(buffer, '\n');
    //remainder = NULL;
    //if (i < BUFFER_SIZE - 1)
    //    return (remainder);
    if (i >= 0)
    {
        remainder = ft_substr(buffer, i + 1, BUFFER_SIZE - (i + 1));
    }
    return (remainder);
}

char *get_next_line(int fd)
{
    char *buffer;
    char *line;
    static char *remainder = NULL;

    buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
    if (!buffer)
        return (NULL);
    if (!remainder)
    {
        remainder = malloc((BUFFER_SIZE) * sizeof(char));
        if (!remainder)
            return (NULL);
    }
    line = ft_strjoin(remainder, line);
    while (ft_strchr(buffer, '\n') == -1)
    {
        read(fd, buffer, BUFFER_SIZE);
        if (ft_strchr(buffer, '\n') >= 0)
        {
            remainder = capture_remainder(buffer);
            buffer = capture_line(buffer);
        }
        line = ft_strjoin(line, buffer);
    }
    //if EOF free(remainder);
    if (read(fd, buffer, BUFFER_SIZE) == 0)
        free(remainder);
    free(buffer);
    return (line);
}

int main(){
    int fd;
    char *text;
    int i;

    fd = open("file.txt", O_RDONLY);
    i = 0;
    while (i < 3)
    {
        text = get_next_line(fd);
        printf("%s", text);
        i++;
    }
    close(fd);
    free(text);
}