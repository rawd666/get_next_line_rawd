#include "get_next_line.h"

static char *capture_line(char *buffer)
{
    char *line;
    int i;

    i = ft_strchr(buffer, '\n');
    if (i >= 0)
        line = ft_substr(buffer, 0, i + 1);
    else
    {
        line = malloc((BUFFER_SIZE + 1) * sizeof(char));
        if (!line)
            return (NULL);
        line = buffer;
    }
    return (line);
}

static char *capture_remainder(char *buffer)
{
    char *remainder;
    int i;

    i = ft_strchr(buffer, '\n');
    remainder = NULL;
    if (i >= 0)
    {
        remainder = ft_substr(buffer, i + 1, BUFFER_SIZE - (i + 1));
    }
    else
        remainder = NULL;
    return (remainder);
}

char *get_next_line(int fd)
{
    char *buffer;
    char *line;
    static char *remainder;
    int i;

    buffer = malloc((BUFFER_SIZE + 1) * sizeof(char));
    if (buffer == NULL)
        return (NULL);
    i = 0;
    while (ft_strchr(buffer, '\n') == -1)
    {
        read(fd, line + i, BUFFER_SIZE);
        line = ft_strjoin(line, buffer);
        i += BUFFER_SIZE;
    }
    
    //buffer = strjoin(remainder, buffer);
    //free(remainder);
    return (line);
}

int main(){
    int fd;
    char *text;
    int i;

    fd = open("file.txt", O_RDONLY);
    i = 0;
    text = get_next_line(fd);
    printf("%s", text);
    close(fd);
    free(text);
}