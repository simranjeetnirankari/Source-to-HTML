
// #include <stdio.h>
// #include <string.h>
// #include<ctype.h>
// #include "s2html_event.h"

// #define SIZE_OF_SYMBOLS (sizeof(symbols))
// #define SIZE_OF_OPERATORS (sizeof(operators))
// #define WORD_BUFF_SIZE	100

// /********** Internal states and event of parser **********/
// typedef enum
// {
// 	PSTATE_IDLE,
// 	PSTATE_PREPROCESSOR_DIRECTIVE,
// 	PSTATE_SUB_PREPROCESSOR_MAIN,
// 	PSTATE_SUB_PREPROCESSOR_RESERVE_KEYWORD,
// 	PSTATE_SUB_PREPROCESSOR_ASCII_CHAR,
// 	PSTATE_HEADER_FILE,
// 	PSTATE_RESERVE_KEYWORD,
// 	PSTATE_NUMERIC_CONSTANT,
// 	PSTATE_STRING,
// 	PSTATE_SINGLE_LINE_COMMENT,
// 	PSTATE_MULTI_LINE_COMMENT,
// 	PSTATE_ASCII_CHAR
// }pstate_e;

// /********** global variables **********/

// /* parser state variable */
// static pstate_e state = PSTATE_IDLE;

// /* sub state is used only in preprocessor state */
// static pstate_e state_sub = PSTATE_SUB_PREPROCESSOR_MAIN;

// /* event variable to store event and related properties */
// static pevent_t pevent_data;
// static int event_data_idx=0;

// static char word[WORD_BUFF_SIZE];
// static int word_idx=0;


// static char* res_kwords_data[] = {"const", "volatile", "extern", "auto", "register",
//    						   "static", "signed", "unsigned", "short", "long", 
// 						   "double", "char", "int", "float", "struct", 
// 						   "union", "enum", "void", "typedef", ""
// 						  };

// static char* res_kwords_non_data[] = {"goto", "return", "continue", "break", 
// 							   "if", "else", "for", "while", "do", 
// 							   "switch", "case", "default","sizeof", ""
// 							  };

// static char operators[] = {'/', '+', '*', '-', '%', '=', '<', '>', '~', '&', ',', '!', '^', '|'};
// static char symbols[] = {'(', ')', '{', '[', ':', '}', ']', ';'}; 

// /********** state handlers **********/
// pevent_t * pstate_idle_handler(FILE *fd, int ch);
// pevent_t * pstate_single_line_comment_handler(FILE *fd, int ch);
// pevent_t * pstate_multi_line_comment_handler(FILE *fd, int ch);
// pevent_t * pstate_numeric_constant_handler(FILE *fd, int ch);
// pevent_t * pstate_string_handler(FILE *fd, int ch);
// pevent_t * pstate_header_file_handler(FILE *fd, int ch);
// pevent_t * pstate_ascii_char_handler(FILE *fd, int ch);
// pevent_t * pstate_reserve_keyword_handler(FILE *fd, int ch);
// pevent_t * pstate_preprocessor_directive_handler(FILE *fd, int ch);
// pevent_t * pstate_sub_preprocessor_main_handler(FILE *fd, int ch);

// /********** Utility functions **********/

// /* function to check if given word is reserved key word */
// static int is_reserved_keyword(char *word)
// {
// 	int idx = 0;

// 	/* search for data type reserved keyword */
// 	while(*res_kwords_data[idx])
// 	{
// 		if(strcmp(res_kwords_data[idx++], word) == 0)
// 			return RES_KEYWORD_DATA;
// 	}

// 	idx = 0; // reset index
// 	/* search for non data type reserved key word */
// 	while(*res_kwords_non_data[idx])
// 	{
// 		if(strcmp(res_kwords_non_data[idx++], word) == 0)
// 			return RES_KEYWORD_NON_DATA;
// 	}

// 	return 0; // word did not match, return false
// }

// /* function to check symbols */
// static int is_symbol(char c)
// {
// 	int idx;
// 	for(idx = 0; idx < SIZE_OF_SYMBOLS; idx++)
// 	{
// 		if(symbols[idx] == c)
// 			return 1;
// 	}

// 	return 0;
// }

// /* function to check operator */
// static int is_operator(char c)
// {
// 	int idx;
// 	for(idx = 0; idx < SIZE_OF_OPERATORS; idx++)
// 	{
// 		if(operators[idx] == c)
// 			return 1;
// 	}

// 	return 0;
// }

// /* to set parser event */
// static void set_parser_event(pstate_e s, pevent_e e)
// {
// 	// pevent_data.data[event_data_idx] = '\0';
// 	// pevent_data.length = event_data_idx;
// 	// event_data_idx = 0;
// 	// state = s;
// 	// pevent_data.type = e;

//     // If the 'word' buffer was used to collect data, copy it to pevent_data.data
//     // This is crucial for events like HEADER_FILE, RESERVE_KEYWORD, NUMERIC_CONSTANT, STRING, ASCII_CHAR
//     // where data is first collected into 'word'.
//     if (word_idx > 0) {
//         strncpy(pevent_data.data, word, PEVENT_DATA_SIZE - 1); // Use PEVENT_DATA_SIZE for safety
//         pevent_data.data[PEVENT_DATA_SIZE - 1] = '\0'; // Ensure null termination
//         pevent_data.length = word_idx;
//     } else {
//         // Otherwise, the data was collected directly into pevent_data.data
//         pevent_data.data[event_data_idx] = '\0';
//         pevent_data.length = event_data_idx;
//     }

//     // Always reset both indices after an event is formed and data is finalized.
//     event_data_idx = 0; 
//     word_idx = 0; // Reset word_idx here too as it's a global buffer for temporary word building
    
// 	state = s;
// 	pevent_data.type = e;
//     pevent_data.property = 0; // Reset property for the new event
// }


// /************ Event functions **********/

// /* This function parses the source file and generate 
//  * event based on parsed characters and string
//  */
// pevent_t *get_parser_event(FILE *fd)
// {
// 	int ch, pre_ch;
// 	pevent_t *evptr = NULL;
// 	/* Read char by char */
// 	while((ch = fgetc(fd)) != EOF)
// 	{
// #ifdef DEBUG
// 	//	putchar(ch);
// #endif
// 		switch(state)
// 		{
// 			case PSTATE_IDLE :
// 				if((evptr = pstate_idle_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_SINGLE_LINE_COMMENT :
// 				if((evptr = pstate_single_line_comment_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_MULTI_LINE_COMMENT :
// 				if((evptr = pstate_multi_line_comment_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_PREPROCESSOR_DIRECTIVE :
// 				if((evptr = pstate_preprocessor_directive_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_RESERVE_KEYWORD :
// 				if((evptr = pstate_reserve_keyword_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_NUMERIC_CONSTANT :
// 				if((evptr = pstate_numeric_constant_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_STRING :
// 				if((evptr = pstate_string_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_HEADER_FILE :
// 				if((evptr = pstate_header_file_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			case PSTATE_ASCII_CHAR :
// 				if((evptr = pstate_ascii_char_handler(fd, ch)) != NULL)
// 					return evptr;
// 				break;
// 			default : 
// 				printf("unknown state\n");
// 				state = PSTATE_IDLE;
// 				break;
// 		}
// 	}

// 	/* end of file is reached, move back to idle state and set EOF event */
// 	set_parser_event(PSTATE_IDLE, PEVENT_EOF);

// 	return &pevent_data; // return final event
// }


// /********** IDLE state Handler **********
//  * Idle state handler identifies
//  ****************************************/

// pevent_t * pstate_idle_handler(FILE *fd, int ch)
// {
// 	int pre_ch;
// 	// Skip whitespace characters in IDLE state without generating an event
//     if (isspace(ch)) {
//         return NULL; 
//     }
// 	switch(ch)
// 	{
// 		case '\'' : // begining of ASCII char 
// 			state = PSTATE_ASCII_CHAR;
//             word[word_idx++] = ch; // Store the opening quote in word
//             ungetc(ch, fd); // Put it back for the handler to re-read
// 			break;

// 		case '/' :
// 			pre_ch = ch;
// 			if((ch = fgetc(fd)) == '*') // multi line comment
// 			{
// 				// if(event_data_idx) // we have regular exp in buffer first process that
// 				// {
// 				// 	fseek(fd, -2L, SEEK_CUR); // unget chars
// 				// 	set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
// 				// 	return &pevent_data;
// 				// }
// 				if(event_data_idx > 0) // We have regular exp in buffer, first process that
// 				{
// 					ungetc(ch, fd); // Put back '*'
//                     ungetc(pre_ch, fd); // Put back '/'
// 					set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
// 					return &pevent_data;
// 				}
// 				else //	multi line comment begin 
// 				{
// #ifdef DEBUG	
// 					printf("Multi line comment Begin : /*\n");
// #endif
// 					state = PSTATE_MULTI_LINE_COMMENT;
// 					pevent_data.data[event_data_idx++] = pre_ch;
// 					pevent_data.data[event_data_idx++] = ch;
// 				}
// 			}
// 			else if(ch == '/') // single line comment
// 			{
// 				// if(event_data_idx) // we have regular exp in buffer first process that
// 				// {
// 				// 	fseek(fd, -2L, SEEK_CUR); // unget chars
// 				// 	set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
// 				// 	return &pevent_data;
// 				// }
// 				if(event_data_idx > 0) // We have regular exp in buffer, first process that
// 				{
// 					ungetc(ch, fd); // Put back '/'
//                     ungetc(pre_ch, fd); // Put back '/'
// 					set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
// 					return &pevent_data;
// 				}
// 				else //	single line comment begin
// 				{
// #ifdef DEBUG	
// 					printf("Single line comment Begin : //\n");
// #endif
// 					state = PSTATE_SINGLE_LINE_COMMENT;
// 					pevent_data.data[event_data_idx++] = pre_ch;
// 					pevent_data.data[event_data_idx++] = ch;
// 				}
// 			}
// 			else // it is regular exp
// 			{
// 				// pevent_data.data[event_data_idx++] = pre_ch;
// 				// pevent_data.data[event_data_idx++] = ch;
// 				ungetc(ch, fd); // Put back the peeked character as it's not part of comment start
// 				pevent_data.data[event_data_idx++] = pre_ch;
//                 // If it's a single operator or symbol, generate an event immediately
//                 if (event_data_idx == 1 && (is_symbol(pevent_data.data[0]) || is_operator(pevent_data.data[0]))) {
//                     set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
//                     return &pevent_data;
//                 }
// 			}
// 			break;
// 		case '#' :
			
// 			// if(event_data_idx) // we have regular exp in buffer first process that
// 			// {
// 			// 	fseek(fd, -1L, SEEK_CUR); // unget chars
// 			// 	set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
// 			// 	return &pevent_data;
// 			// }
// 			if(event_data_idx > 0) // We have regular exp in buffer first process that
// 			{
// 				ungetc(ch, fd); // Put back '#'
// 				set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP);
// 				return &pevent_data;
// 			}
// 			else //	multi line comment begin 
// 			{
// #ifdef DEBUG
// 				printf("Preprocessor directive Begin : /*\n");
// #endif
// 				state = PSTATE_PREPROCESSOR_DIRECTIVE;
// 				state_sub = PSTATE_SUB_PREPROCESSOR_MAIN;
// 				pevent_data.data[event_data_idx++] = ch;
// 			}
// 			break;
// 		case '\"' :
// 			state = PSTATE_STRING;
//             word[word_idx++] = ch; // Store the opening quote in word
//             ungetc(ch, fd); // Put it back for the handler to re-read
// 			break;

// 		case '0' ... '9' : // Detect numeric constant
//             state = PSTATE_NUMERIC_CONSTANT;
//             word[word_idx++] = ch;
//             ungetc(ch, fd); // Put char back, as numeric constant handler will process it.
// 			break;

// 		case 'a' ... 'z' : 
//         case 'A' ... 'Z' :
//         case '_' : // Could be reserved key word or identifier
//             state = PSTATE_RESERVE_KEYWORD;
//             word[word_idx++] = ch;
//             ungetc(ch, fd); // Put char back, as reserve keyword handler will process it.
// 			break;
        
//         default:
//             // If it's a symbol or operator (that hasn't been specifically handled above)
//             if (is_symbol(ch) || is_operator(ch)) {
//                 pevent_data.data[event_data_idx++] = ch;
//                 set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP); // Treat as general regular expression/symbol
//                 return &pevent_data;
//             } else {
//                 // If we reach here, it's an unhandled character or part of some text
//                 pevent_data.data[event_data_idx++] = ch;
//                 set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP); // Default for unclassified chars
//                 return &pevent_data;
//             }
// 			break;
// 	}

// 	return NULL;
// }
// pevent_t * pstate_preprocessor_directive_handler(FILE *fd, int ch)
// {
// 	int tch;
// 	switch(state_sub)
// 	{
// 		case PSTATE_SUB_PREPROCESSOR_MAIN :
// 			return pstate_sub_preprocessor_main_handler(fd, ch);
// 		case PSTATE_SUB_PREPROCESSOR_RESERVE_KEYWORD :
// 			return pstate_reserve_keyword_handler(fd, ch);
// 		case PSTATE_SUB_PREPROCESSOR_ASCII_CHAR :
// 			return pstate_ascii_char_handler(fd, ch);
// 		default :
// 				printf("unknown state\n");
// 				state = PSTATE_IDLE;
// 	}

// 	return NULL;
// }
// pevent_t * pstate_sub_preprocessor_main_handler(FILE *fd, int ch)
// {
// 	/* write a switch case here to detect several events here
// 	 * This state is similar to Idle state with slight difference
// 	 * in state transition.
// 	 * return event data at the end of event
// 	 * else return NULL
// 	 */
//     // Collect characters for the preprocessor directive name (e.g., "include", "define")
//     // into the 'word' buffer.
//     if (isalpha(ch) || ch == '_') {
//         if (word_idx < WORD_BUFF_SIZE - 1) {
//             word[word_idx++] = ch;
//         } else {
//             fprintf(stderr, "Warning: Preprocessor directive name buffer overflow.\n");
//         }
//         pevent_data.data[event_data_idx++] = ch; // Also collect into pevent_data.data for the full directive string
//         return NULL; // Continue collecting
//     } else {
//         // Non-alphabetic character (or underscore) found, end of directive name.
//         word[word_idx] = '\0'; // Null-terminate the collected directive name.

//         // Put the current character back as it marks the end of the name,
//         // and might be the start of the next token.
//         ungetc(ch, fd);
//         printf("DEBUG: pstate_sub_preprocessor_main_handler: end of word '%s', ungetc'ing '%c' (0x%x)\n", word, (char)ch, ch);


//         // Check if the collected word is "include"
//         if (strcmp(word, "include") == 0) {
//             // Found "#include" directive.
//             // Emit the PEVENT_PREPROCESSOR_DIRECTIVE now. The pevent_data.data
//             // already contains "#" followed by "include" and any leading whitespace.
//             set_parser_event(PSTATE_IDLE, PEVENT_PREPROCESSOR_DIRECTIVE);
//             state = PSTATE_HEADER_FILE; // Transition main state to parse the header file name.
//             printf("DEBUG: pstate_sub_preprocessor_main_handler: #include found. Emitting PREPROCESSOR_DIRECTIVE, transitioning to HEADER_FILE. Data: '%s'\n", pevent_data.data);
//             return &pevent_data; // Return the #include event
//         } 
//         // Add more directive types here (e.g., "define", "if", "ifdef")
//         else if (strcmp(word, "define") == 0) {
//             // For #define, the next part is typically an identifier (macro name)
//             // and then an optional value.
//             // We should reset word_idx here for the next use.
//             set_parser_event(PSTATE_PREPROCESSOR_DIRECTIVE, PEVENT_PREPROCESSOR_DIRECTIVE); // Emit #define
//             state_sub = PSTATE_SUB_PREPROCESSOR_RESERVE_KEYWORD; // Transition sub-state for macro name
//             printf("DEBUG: pstate_sub_preprocessor_main_handler: #define found. Emitting PREPROCESSOR_DIRECTIVE, transitioning sub-state to RESERVE_KEYWORD. Data: '%s'\n", pevent_data.data);
//             return &pevent_data;
//         }
//         // ... handle other preprocessor directives like #if, #ifdef etc.
//         else {
//             // For other directives or general preprocessor line content,
//             // continue collecting the rest of the line until newline or EOF.
//             // The pevent_data.data already contains what's collected so far.
//             // Now, we switch to PSTATE_IDLE after emitting the event for the directive.
//             set_parser_event(PSTATE_IDLE, PEVENT_PREPROCESSOR_DIRECTIVE);
//             printf("DEBUG: pstate_sub_preprocessor_main_handler: Other directive '%s' found. Emitting PREPROCESSOR_DIRECTIVE, transitioning to IDLE. Data: '%s'\n", word, pevent_data.data);
//             return &pevent_data;
//         }
//     }
// }

// pevent_t * pstate_header_file_handler(FILE *fd, int ch)
// {
// 	/* write a switch case here to store header file name
// 	 * return event data at the end of event
// 	 * else return NULL
// 	 */
// 	static int header_type = 0; // 0: none, 1: <>, 2: ""

//     printf("DEBUG: pstate_header_file_handler: received char '%c' (0x%x), header_quote_type=%d, word_idx=%d, current word: '%s'\n", (char)ch, ch, header_type, word_idx, word);

//     // If we haven't found the opening delimiter yet
//     if (header_type == 0) {
//         if (isspace(ch)) {
//             printf("DEBUG: pstate_header_file_handler: Skipping whitespace '%c' (before delimiter)\n", (char)ch);
//             return NULL; // Skip leading whitespace
//         }
//         else if (ch == '<') {
//             header_type = 1; // Standard header
//             printf("DEBUG: pstate_header_file_handler: Detected '<'\n");
//         } else if (ch == '"') {
//             header_type = 2; // User-defined header
//             printf("DEBUG: pstate_header_file_handler: Detected '\"'\n");
//         } else {
//             // Error: unexpected character, put it back and reset
//             fprintf(stderr, "Error: Expected '<' or '\"' for header file, got '%c'.\n", (char)ch);
//             ungetc(ch, fd);
//             state = PSTATE_IDLE; // Or error state
//             header_type = 0; // Reset for next time
//             word_idx = 0; // Clear word buffer
//             return NULL; // Return NULL as no valid event started
//         }
//         word[word_idx++] = ch; // Store the opening quote/bracket
//         return NULL; // Continue collecting the header name
//     }

//     // This part is executed for characters *after* the opening bracket/quote.
//     word[word_idx++] = ch; // Collect characters into word buffer
//     printf("DEBUG: pstate_header_file_handler: Collecting char '%c', word is now '%s'\n", (char)ch, word);

//     // Check for closing delimiter
//     if ((header_type == 1 && ch == '>') || (header_type == 2 && ch == '"')) {
//         set_parser_event(PSTATE_IDLE, PEVENT_HEADER_FILE);
//         pevent_data.property = (header_type == 1) ? STD_HEADER_FILE : USER_HEADER_FILE;
//         header_type = 0; // Reset for next header
//         // word_idx is reset by set_parser_event
//         printf("DEBUG: pstate_header_file_handler: Header file complete. Data: '%s'\n", pevent_data.data);
//         return &pevent_data;
//     }

//     if (ch == '\n' || ch == EOF) {
//         // Error: Header file not properly closed
//         fprintf(stderr, "Error: Incomplete header file specification (missing closing delimiter).\n");
//         set_parser_event(PSTATE_IDLE, PEVENT_NULL); // Or a specific error event
//         header_type = 0;
//         return &pevent_data; // Return something to clear the state
//     }

// 	return NULL;
// }
// pevent_t * pstate_reserve_keyword_handler(FILE *fd, int ch)
// {
// 	/* write a switch case here to store words
// 	 * return event data at the end of event
// 	 * else return NULL
// 	 */
// 	// Collect alphanumeric characters and underscore
//     if (isalnum(ch) || ch == '_') {
//         if (word_idx < WORD_BUFF_SIZE - 1) {
//             word[word_idx++] = ch;
//         } else {
//             // Buffer overflow, handle error or truncate
//             fprintf(stderr, "Warning: Identifier/keyword buffer overflow.\n");
//         }
//         // If this handler is called from preprocessor directive, also store in pevent_data.data
//         if (state == PSTATE_PREPROCESSOR_DIRECTIVE && state_sub == PSTATE_SUB_PREPROCESSOR_RESERVE_KEYWORD) {
//             pevent_data.data[event_data_idx++] = ch;
//         }
//         return NULL; // Continue collecting
//     } else {
//         // Non-alphanumeric or underscore character found, meaning the word is complete
//         word[word_idx] = '\0'; // Null-terminate the collected word

//         // Check if it's a reserved keyword
//         int keyword_type = is_reserved_keyword(word);

//         // If called from preprocessor context
//         if (state == PSTATE_PREPROCESSOR_DIRECTIVE) {
//             // This is a macro name or argument within a #define/#if directive
//             // The directive is still being built in pevent_data.data
//             // We should transition state_sub or emit the full directive.
//             // For #define, after macro name, we might expect a value.
//             // This logic can be expanded. For now, we'll return to main preprocessor sub-state.
//             state_sub = PSTATE_SUB_PREPROCESSOR_MAIN; // Return to general preprocessor parsing
//             ungetc(ch, fd); // Put char back for next processing in main handler
//             return NULL; // Don't emit event here if it's part of a larger directive
//         }
//         // Original behavior for standalone reserved keywords
//         else if (keyword_type != 0) {
//             set_parser_event(PSTATE_IDLE, PEVENT_RESERVE_KEYWORD);
//             pevent_data.property = keyword_type;
//         } else {
//             // If not a reserved keyword, it's a regular identifier
//             set_parser_event(PSTATE_IDLE, PEVENT_REGULAR_EXP); // Treating identifiers as regular expressions for now based on available events
//             // A dedicated PEVENT_IDENTIFIER would be better
//         }
        
//         // Put the last character back, as it's not part of this token
//         ungetc(ch, fd); 
//         return &pevent_data;
//     }

//     return NULL;
// }
// pevent_t * pstate_numeric_constant_handler(FILE *fd, int ch)
// {
// 	/* write a switch case here to store digits
// 	 * return event data at the end of event
// 	 * else return NULL
// 	 */
// 	// Collect digits, decimal point, and 'e'/'E' for scientific notation
//     if (isdigit(ch) || ch == '.' || (tolower(ch) == 'e' && strchr(word, 'e') == NULL)) { // Basic check for 'e' (only one 'e')
//         if (word_idx < WORD_BUFF_SIZE - 1) {
//             word[word_idx++] = ch;
//         } else {
//             fprintf(stderr, "Warning: Numeric constant buffer overflow.\n");
//         }
//         // If this handler is called from preprocessor directive, also store in pevent_data.data
//         if (state == PSTATE_PREPROCESSOR_DIRECTIVE && state_sub == PSTATE_SUB_PREPROCESSOR_MAIN) { // Assuming it's part of a directive value
//              pevent_data.data[event_data_idx++] = ch;
//         }
//         return NULL; // Continue collecting
//     } else {
//         // Non-numeric character found, meaning the number is complete
//         word[word_idx] = '\0'; // Null-terminate the collected number
        
//         // If called from preprocessor context, transition back to main sub-state
//         if (state == PSTATE_PREPROCESSOR_DIRECTIVE) {
//             state_sub = PSTATE_SUB_PREPROCESSOR_MAIN;
//             ungetc(ch, fd); // Put char back for next processing
//             return NULL; // Don't emit event here if it's part of a larger directive
//         }

//         set_parser_event(PSTATE_IDLE, PEVENT_NUMERIC_CONSTANT);
        
//         // Put the last character back, as it's not part of this token
//         ungetc(ch, fd);
//         return &pevent_data;
//     }

// 	return NULL;
// }
// pevent_t * pstate_string_handler(FILE *fd, int ch)
// {
// 	/* write a switch case here to store string
// 	 * return event data at the end of event
// 	 * else return NULL
// 	 */
// 	// Collect characters until the closing double quote
//     pevent_data.data[event_data_idx++] = ch; // Store the current character

//     if (ch == '\\') { // Handle escape sequence
//         // Peek the next character and store it as well
//         if ((ch = fgetc(fd)) != EOF) {
//             pevent_data.data[event_data_idx++] = ch;
//         } else {
//             // EOF inside escape sequence, error
//             fprintf(stderr, "Error: Unexpected EOF in string escape sequence.\n");
//             set_parser_event(PSTATE_IDLE, PEVENT_NULL); // Or a specific error event
//             return &pevent_data;
//         }
//     } else if (ch == '\"') { // Closing double quote
//         // If called from preprocessor context, do not emit separate string event
//         if (state == PSTATE_PREPROCESSOR_DIRECTIVE) {
//             state_sub = PSTATE_SUB_PREPROCESSOR_MAIN; // Return to main preprocessor sub-state
//             return NULL; // Don't emit string event here, it's part of the directive
//         }
//         set_parser_event(PSTATE_IDLE, PEVENT_STRING);
//         return &pevent_data;
//     }

//     if (ch == '\n' || ch == EOF) {
//         // Error: String not properly closed (no closing quote before newline/EOF)
//         fprintf(stderr, "Error: Incomplete string literal (missing closing '\"').\n");
//         set_parser_event(PSTATE_IDLE, PEVENT_NULL); // Or a specific error event
//         return &pevent_data; // Return something to clear the state
//     }

// 	return NULL;
// }

// pevent_t * pstate_single_line_comment_handler(FILE *fd, int ch)
// {
// 	int pre_ch;
// 	switch(ch)
// 	{
// 		case '\n' : /* single line comment ends here */
// #ifdef DEBUG	
// 			printf("\nSingle line comment end\n");
// #endif
// 			pre_ch = ch;
// 			pevent_data.data[event_data_idx++] = ch;
// 			set_parser_event(PSTATE_IDLE, PEVENT_SINGLE_LINE_COMMENT);
// 			return &pevent_data;
// 		default :  // collect single line comment chars
// 			pevent_data.data[event_data_idx++] = ch;
// 			break;
// 	}

// 	return NULL;
// }
// pevent_t * pstate_multi_line_comment_handler(FILE *fd, int ch)
// {
// 	int pre_ch;
// 	switch(ch)
// 	{
// 		case '*' : /* comment might end here */
// 			pre_ch = ch;
// 			pevent_data.data[event_data_idx++] = ch;
// 			if((ch = fgetc(fd)) == '/')
// 			{
// #ifdef DEBUG	
// 				printf("\nMulti line comment End : */\n");
// #endif
// 				pre_ch = ch;
// 				pevent_data.data[event_data_idx++] = ch;
// 				set_parser_event(PSTATE_IDLE, PEVENT_MULTI_LINE_COMMENT);
// 				return &pevent_data;
// 			}
// 			else // multi line comment string still continued
// 			{
// 				pevent_data.data[event_data_idx++] = ch;
// 			}
// 			break;
// 		case '/' :
// 			/* go back by two steps and read previous char */
// 			fseek(fd, -2L, SEEK_CUR); // move two steps back
// 			pre_ch = fgetc(fd); // read a char
// 			fgetc(fd); // to come back to current offset

// 			pevent_data.data[event_data_idx++] = ch;
// 			if(pre_ch == '*')
// 			{
// 				set_parser_event(PSTATE_IDLE, PEVENT_MULTI_LINE_COMMENT);
// 				return &pevent_data;
// 			}
// 			break;
// 		default :  // collect multi-line comment chars
// 			pevent_data.data[event_data_idx++] = ch;
// 			break;
// 	}

// 	return NULL;
// }
// pevent_t * pstate_ascii_char_handler(FILE *fd, int ch)
// {
// 	/* write a switch case here to store ASCII chars
// 	 * return event data at the end of event
// 	 * else return NULL
// 	 */
// 	// Collect the character inside the single quotes
//     pevent_data.data[event_data_idx++] = ch;

//     if (ch == '\\') { // Handle escape sequence
//         // Peek the next character and store it as well
//         if ((ch = fgetc(fd)) != EOF) {
//             pevent_data.data[event_data_idx++] = ch;
//         } else {
//             // EOF inside escape sequence, error
//             fprintf(stderr, "Error: Unexpected EOF in character escape sequence.\n");
//             set_parser_event(PSTATE_IDLE, PEVENT_NULL);
//             return &pevent_data;
//         }
//     }

//     // After the character (or escape sequence), expect a closing single quote
//     if ((ch = fgetc(fd)) == '\'') {
//         pevent_data.data[event_data_idx++] = ch; // Store the closing quote
//         // If called from preprocessor context, do not emit separate char event
//         if (state == PSTATE_PREPROCESSOR_DIRECTIVE) {
//             state_sub = PSTATE_SUB_PREPROCESSOR_MAIN; // Return to main preprocessor sub-state
//             return NULL; // Don't emit char event here, it's part of the directive
//         }
//         set_parser_event(PSTATE_IDLE, PEVENT_ASCII_CHAR);
//         return &pevent_data;
//     } else {
//         // Error: Character literal not properly closed or too many characters
//         fprintf(stderr, "Error: Invalid character literal (missing closing '' or too many chars).\n");
//         ungetc(ch, fd); // Put back the unexpected character
//         set_parser_event(PSTATE_IDLE, PEVENT_NULL); // Or a specific error event
//         return &pevent_data;
//     }
	
// 	return NULL; // Should not reach here if logic is correct
// }
// // Helper function to unget a character (since fseek(-1L, SEEK_CUR) might not be ideal for all streams)
// // For simplicity and consistency with existing code, using ungetc where possible.
// static int ungetc_safe(int character, FILE *stream) {
//     // fseek(-1L, SEEK_CUR) is generally reliable on regular files.
//     // ungetc is safer for arbitrary streams but only guarantees one character.
//     return ungetc(character, stream);
// }
// /**** End of file ****/
