// objective: test the reason of the [[nodiscard]] attribute
// check: struct_error_info.xml
// check: class_parser.xml
// check: 128__nodiscard__reason_8cpp.xml

//! Type whose values must not be discarded
struct [[nodiscard("An ErrorInfo must be checked")]] ErrorInfo {
    //! the error code
    int code;
};

//! A parser
class Parser {
  public:
    //! nodiscard without a reason
    [[nodiscard]]
    bool plain();

    //! nodiscard with a reason
    [[nodiscard("check the result for parse errors")]]
    bool parse();

    [[nodiscard("returned *buffer* must be freed by the caller")]]
    char *undocumentedAlloc();

    /*! Combined with other attributes in one list */
    [[ maybe_unused, nodiscard ( "the `count` is needed" ) ]]
    int count();

    /*! nodiscard reason followed by a deprecated reason in a separate list */
    [[nodiscard("needed for later")]] [[deprecated("Use parse() instead")]]
    bool oldParse();

    /*! deprecated reason followed by a nodiscard reason in a separate list */
    [[deprecated("Use count() instead")]] [[nodiscard("needed for later")]]
    int oldCount();

    [[nodiscard("comment after the attribute")]]
    /*! Brief description after the attribute.
     *
     *  More details.
     */
    int after();
};

//! free function with a nodiscard reason
[[nodiscard("the handle must be closed")]] int openHandle();
