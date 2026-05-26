# pipex

Unix pipe recreation project written in C as part of the 42 programming curriculum.

The program reproduces the behavior of a two-command shell pipeline:

```bash
< infile cmd1 | cmd2 > outfile
```

Equivalent usage with `pipex`:

```bash
./pipex infile "cmd1" "cmd2" outfile
```

## Build

```bash
make
```

## Example

```bash
echo -e "hello\nworld\nhello 42" > infile
./pipex infile "grep hello" "wc -l" outfile
cat outfile
```

This is equivalent to:

```bash
< infile grep hello | wc -l > outfile
```

## Clean

```bash
make clean
make fclean
make re
```

## Concepts practiced

- Unix processes with `fork`
- Pipes with `pipe`
- File descriptor redirection with `dup2`
- Program execution with `execve`
- PATH resolution
- Error handling and memory cleanup
