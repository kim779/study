/* =============================================================================================== */
/* 인증서버_확장 DDL Script                                                                        */
/*                                                                                                 */
/* 작성일 : 2021년 02월 22일                                                                       */
/* 작성자 : 홍승재                                                                                 */
/* 수정일 : 2021년 02월 22일                                                                       */
/* 수정자 : 홍승재                                                                                 */
/* =============================================================================================== */

/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_AUTH_TRAN_M 인증거래_기본                                                             */
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_AUTH_TRAN_M
(
    CERT_SEQ_NO            VARCHAR2(12        )   NOT NULL            /* 인증서일련번호            */
  , RQST_CHNL_DCD          VARCHAR2(20        )   NOT NULL            /* 매체구분코드              */
  , AUTH_TRAN_NO           VARCHAR2(20        )   NOT NULL            /* 인증거래번호              */
  , CRTC_PTRN_DCD          VARCHAR2(2         )   NOT NULL            /* 인증유형구분코드          */
  , CUST_NO                VARCHAR2(20        )   NOT NULL            /* 고객번호                  */
  , AUTH_TRAN_REG_TS       VARCHAR2(17        )   NOT NULL            /* 인증거래등록일시          */
  , SYS_LAST_MOD_TS        VARCHAR2(17        )   NOT NULL            /* 시스템최종변경일시        */
  , SYS_LAST_MOD_ID        VARCHAR2(50        )   NOT NULL            /* 시스템최종변경ID          */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_AUTH_TRAN_M_PK
    ON TB_ATPASS_AUTH_TRAN_M (CERT_SEQ_NO, RQST_CHNL_DCD, AUTH_TRAN_NO) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_AUTH_TRAN_M 
--  ADD CONSTRAINT IDX_ATPASS_AUTH_TRAN_M_PK PRIMARY KEY (CERT_SEQ_NO, RQST_CHNL_DCD, AUTH_TRAN_NO);

COMMENT ON TABLE   TB_ATPASS_AUTH_TRAN_M                           IS '인증거래_기본';
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.CERT_SEQ_NO               IS '인증서일련번호';       
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.RQST_CHNL_DCD             IS '매체구분코드';         
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.AUTH_TRAN_NO              IS '인증거래번호';       
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.CRTC_PTRN_DCD             IS '인증유형구분코드';       
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.CUST_NO                   IS '고객번호';       
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.AUTH_TRAN_REG_TS          IS '인증거래등록일시';       
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.SYS_LAST_MOD_TS           IS '시스템최종변경일시'; 
COMMENT ON COLUMN  TB_ATPASS_AUTH_TRAN_M.SYS_LAST_MOD_ID           IS '시스템최종변경ID';

