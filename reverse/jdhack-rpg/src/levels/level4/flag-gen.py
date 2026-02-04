from argparse import ArgumentParser
from textwrap import dedent, indent
import random 

PROGRAM = """
start: 
  push end0 
  push prompt 
  jmp puts 
end0:
  push end1
  push 0x{:x}
  push string
  jmp fgets
end1:
  push end2
  push string
  jmp check_flag
end2:
  jfalse failure 
  push end3
  push win
  jmp puts
end3:
  push end4
  push string 
  jmp puts 
end4:
  push 125
  syscall 2
  pop 
  push 0                ; Success return value
  jmp end5 
failure:
  push 1                ; Failure return value
  push end5 
  push lost 
  jmp puts
end5:
  push 10
  syscall 2
  pop
  halt

prompt:
  .data "Choose your words carefully Dovah", 0

win:
  .data "Congratulations, you can validate with:", 10, 
        "JDHACK{{", 0

lost:
  .data "Language is Knowledge, Knowledge is Power.", 10, "You are not powerfull enough!", 0 

string:
  .data {} 

fgets:
  push fgets_addr       ; Function prologue: save parameters
  exch 
  store 

  push fgets_size
  exch 
  store 

fgets_loop:             ; Main reading loop
  
  push fgets_size       ; Check the remaining size 
  load 
  jfalse fgets_max_read 
  pop

  syscall 1             ; Read one character
  dup 
  push 10
  sub 
  jfalse fgets_newline  ; Check for newline 
  pop 

  push fgets_addr       ; Load string address
  load 
  exch 
  store                 ; Store character

  push fgets_addr       ; Increment address  
  dup
  load 
  push 1 
  add 
  store 

  push fgets_size       ; Decrement size
  dup
  load 
  push 1 
  sub
  store 

  jmp fgets_loop

fgets_newline:          ; Newline was found
  pop 
  push fgets_addr       ; Add terminating null byte
  load 
  push 0
  store
  jmp fgets_end

fgets_max_read:         ; Maximum number of bytes read
  push fgets_addr       ; Add terminating null byte to the last valid element of the data
  load 
  push 1
  sub 
  push 0
  store

fgets_end:              ; Function epilogue
  pop
  ret 

fgets_addr:             ; Temporary storage for parameters
  .data 0 

fgets_size:
  .data 0

puts:
  dup                   ; Duplicate the address parameter
  load                  ; Load current character 

  jfalse end_puts       ; Check for null bytes

  syscall 2             ; Not a null byte, print it 
  pop

  push 1                ; Increment address 
  add

  jmp puts              ; Loop

end_puts:               ; Cleanup the stack
  pop
  pop
  ret

"""

def main():
    parser = ArgumentParser(description="Generate the flag verification function")
    parser.add_argument("-s", "--seed", type=int, default=1337, help="The seed to use for generating the function")
    parser.add_argument("-f", "--flag", type=str, default="c0NgraTS_D0v@KiN", help="The flag to encode")
    
    args = parser.parse_args()
    random.seed(args.seed)
    flag = args.flag 

    print(PROGRAM.format(
        len(flag) + 1,
        ", ".join((["0"] * (len(flag) + 1)))
    ))

    # Function prologue
    print(dedent(
    """
    check_flag: 
       push check_flag_addr       ; Function prologue: save parameters
       exch 
       store 

       push check_flag_value      ; Reset flag value (in case it was previously modified) 
       push 0x00
       store
    """), end='')

    for c in flag:
        # First we need to check if the reach the end of the flag 
        print(indent(dedent(
        """ 
        push check_flag_addr
        load 
        load
        jfalse check_flag_end      ; Jump to end if NULL
        """), '   '), end='')
        # Choose a random operation
        op = random.randint(0, 4)
        if op == 0: # Add
            value = random.randint(16, 128) 
            print(indent(dedent(
            """
            push 0x{:x}
            add
            push 0x{:x} 
            equ                        ; Check if '{}' ({}) + {} == {}
            """
            ).format(value, value + ord(c), c, ord(c), value, value + ord(c)), '   '), end='')
        elif op == 1: # Sub
            value = random.randint(16, ord(c)) 
            print(indent(dedent(
            """
            push 0x{:x}
            sub 
            push 0x{:x} 
            equ                        ; Check if '{}' ({}) - {} == {}
            """
            ).format(value, ord(c) - value, c, ord(c), value, ord(c) - value), '   '), end='')
        elif op == 2: # Mul
            value = random.randint(16, 128) 
            print(indent(dedent(
            """
            push 0x{:x}
            mul 
            push 0x{:x} 
            equ                        ; Check if '{}' ({}) * {} == {}
            """
            ).format(value, int(value * ord(c)), c, ord(c), value, int(value * ord(c))), '   '), end='')
        elif op == 3: # Div
            # Special case for div as we want to usure there is no reminder 
            value = random.randint(2, ord(c)) 
            while ord(c) % value != 0:
                value = random.randint(2, ord(c)) 
            print(indent(dedent(
            """
            push 0x{:x}
            div 
            push 0x{:x} 
            equ                        ; Check if '{}' ({}) / {} == {}
            """
            ).format(value, int(ord(c) / value), c, ord(c), value, int(ord(c) / value)), '   '), end='')
        elif op == 4: # Xor
            value = random.randint(16, 128) 
            print(indent(dedent(
            """
            push 0x{:x}
            xor 
            push 0x{:x} 
            equ                        ; Check if '{}' ({}) ^ {} == {}
            """
            ).format(value, int(value ^ ord(c)), c, ord(c), value, int(value ^ ord(c))), '   '), end='')

        # Update the value based on the result of the test (located at the top of the stack)
        print(indent(dedent(
        """
        push check_flag_value      ; Write one or zero depending on the result of the test
        load
        add 
        push check_flag_value
        exch 
        store

        push check_flag_addr       ; Increment pointer 
        dup
        load 
        push 1
        add
        store
        """
        ), '   '), end='')

    # Function epilogue & variables
    print(dedent(
    """
        push 0x1337               ; Stupid value that will be pop just after (because if we are coming from NULL byte check we need to pop character)
    check_flag_end:               ; End of the function return the result
        pop 

        push check_flag_value     ; Load return value & return from the function
        load 
        push 0x{:x}
        equ
        exch

        ret
        
    check_flag_addr:              ; Temporary variable to store the flag address
        .data 0

    check_flag_value:             ; Our return value
        .data 0
    """
    ).format(len(flag)))

if __name__ == '__main__':
    main()
