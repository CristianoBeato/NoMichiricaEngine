
#pragma only

/// argument completion function
typedef void ( *argCompletion_t )( const crCommandArguments& args, void( *callback )( const char* s ) );


class crConsoleVariable
{
public:
        
    enum Flags_t : uint32_t
    {
        ALL			= 0xFFFF,	// all flags
        BOOL		= 1 << 0,	// variable is a boolean
        INTEGER		= 1 << 1,	// variable is an integer
        FLOAT		= 1 << 2,	// variable is a float
        SYSTEM		= 1 << 3,	// system variable
        RENDERER	= 1 << 4,	// renderer variable
        SOUND		= 1 << 5,	// sound variable
        GUI			= 1 << 6,	// gui variable
        GAME		= 1 << 7,	// game variable
        TOOL		= 1 << 8,	// tool variable
        USERINFO    = 1 << 9,   // ("sent to servers, available to menu") here
        SERVERINFO	= 1 << 10,	// sent from servers, available to menu
        NETWORKSYNC	= 1 << 11,	// cvar is synced from the server to clients
        STATIC		= 1 << 12,	// statically declared, not user created
        CHEAT		= 1 << 13,	// variable is considered a cheat
        NOCHEAT		= 1 << 14,	// variable is not considered a cheat
        INIT		= 1 << 15,	// can only be set from the command-line
        ROM			= 1 << 16,	// display only, cannot be set by user at all
        ARCHIVE		= 1 << 17,	// set to cause it to be saved to a config file
        MODIFIED	= 1 << 18	// set when the variable is modified
    };

    
    crConsoleVariable( const crString &in_Name, const bool in_Value, const crString &in_Description, const uint32_t in_Flags );
    crConsoleVariable( const crString &in_Name, const int in_Value, const crString &in_Description, const uint32_t in_Flags );
    crConsoleVariable( const crString &in_Name, const float in_Value, const crString &in_Description, const uint32_t in_Flags );
    crConsoleVariable( const crString &in_Name, const crString &in_Value, const crString &in_Description, const uint32_t in_Flags );
    
    virtual ~crConsoleVariable( void );

    const crString  Name( void ) const {}
	const crString  Description( void ) const {}
	uint32_t        Flags( void ) const {}
	float			GetMinValue( void ) const { }
	float			GetMaxValue( void ) const { }
	
	const bool      IsModified( void ) const { }
    void					SetModified( void ) { }
    void					ClearModified( void ) {}
	
	const char* 			GetString( void ) const { }
	bool					GetBool( void ) const { }
	int32_t                 GetInteger( void ) const {}
	float					GetFloat( void ) const {}
	

private:

    // Can't use defalt constructor;
    crConsoleVariable( void ) = delete;

    // Disable copy constructor
    crConsoleVariable( const crConsoleVariable& ) = delete;
};

class crCommandArguments
{
public:
    crCommandArguments( void ) : m_argCount( 0 )
    {
    }

    crCommandArguments( const crString &in_Text, const bool in_KeepAsStrings )
	{
		TokenizeString( in_text, in_keepAsStrings );
	}

    ~crCommandArguments( void )
    {
    }

    /// @brief The functions that execute commands get their parameters with these functions.
	inline uint32_t Count( void ) const{ return m_argCount; }

    // Argv() will return an empty string, not nullptr if arg >= argc.
	inline const crString   Argv( const uint32_t in_ArgIndex ) const
	{
		return ( in_ArgIndex < m_argCount ) ? m_argArray[in_ArgIndex] : crString();
	}

private:
    static constexpr uint32_t    MAX_COMMAND_ARGS = 64;
	static constexpr uint32_t    MAX_COMMAND_STRING = 2 * 1024;
	
	int			m_argCount;								// number of arguments
	crString    m_argArray[MAX_COMMAND_ARGS];           // points into tokenized
	char        m_tokenized[MAX_COMMAND_STRING];        // will have 0 bytes inserted
};

class crConsoleCommands
{
public:    
    // command function
    typedef void ( *cmdFunction_t )( const crCommandArguments& args );

    // command flags
    enum Flags_t : uint16_t 
    {
        FL_ALL				= 0x3F,
        FL_CHEAT			= 1 << 0,	// command is considered a cheat
        FL_SYSTEM			= 1 << 1,	// system command
        FL_RENDERER			= 1 << 2,	// renderer command
        FL_SOUND			= 1 << 3,	// sound command
        FL_GAME				= 1 << 4,	// game command
        FL_TOOL				= 1 << 5	// tool command
    };

    // parameters for command buffer stuffing
    enum Execution_t : uint8_t
    {
        EXEC_NOW,						// don't return until completed
        EXEC_INSERT,					// insert at current position, but don't run yet
        EXEC_APPEND						// add to end of the command buffer (normal case)
    } ;
    

    virtual ~crConsoleCommands( void ) = 0;


};
