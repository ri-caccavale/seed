
(cl:in-package :asdf)

(defsystem "roseed-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "Object" :depends-on ("_package_Object"))
    (:file "_package_Object" :depends-on ("_package"))
    (:file "AllObject" :depends-on ("_package_AllObject"))
    (:file "_package_AllObject" :depends-on ("_package"))
    (:file "ResultField" :depends-on ("_package_ResultField"))
    (:file "_package_ResultField" :depends-on ("_package"))
    (:file "Result" :depends-on ("_package_Result"))
    (:file "_package_Result" :depends-on ("_package"))
  ))