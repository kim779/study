CREATE INDEX IDX_ATPASS_CERT_M_05 ON TB_ATPASS_CERT_M(ISNC_TS, CERT_STTS_DCD) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_06 ON TB_ATPASS_CERT_M (ISNC_TS, CUST_NO) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_CERT_M_07 ON TB_ATPASS_CERT_M (DCRD_TS, CUST_NO) TABLESPACE TS_HFCA_I01;

CREATE INDEX IDX_ATPASS_OTP_M_03 ON TB_ATPASS_OTP_M (ISNC_TS, CUST_NO) TABLESPACE TS_HFCA_I01;
CREATE INDEX IDX_ATPASS_OTP_M_04 ON TB_ATPASS_OTP_M (DCRD_TS, CUST_NO) TABLESPACE TS_HFCA_I01;

alter table TB_ATPASS_OTP_M add (RQST_CHNL_DCD VARCHAR2(20))
;

COMMENT ON COLUMN  TB_ATPASS_OTP_M.RQST_CHNL_DCD             IS '최초발급매체구분코드';




/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_DTL_M 모바일OTP상세기본
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_DTL_M
(
    OTP_SEQ_NO               VARCHAR2(12         )  NOT NULL           /* OTP일련번호                */
  , CUST_NO                  VARCHAR2(20         )  NOT NULL           /* 고객번호                   */
  , RQST_CHNL_DCD            VARCHAR2(20         )  NOT NULL           /* 매체구분코드               */
  , USR_CCTN_MCTL_ID         VARCHAR2(200        )  NOT NULL           /* 이용자접속기기ID           */
  , DOWNLOAD_YN              VARCHAR2(1          )  NOT NULL           /* OTP키다운로드여부(Y:다운,N:발급) */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_DTL_M_PK
    ON TB_ATPASS_OTP_DTL_M (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_DTL_M
--    ADD CONSTRAINT IDX_ATPASS_OTP_DTL_M_PK PRIMARY KEY (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_OTP_DTL_M                              IS '모바일OTP상세기본';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.OTP_SEQ_NO                   IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.CUST_NO                      IS '고객번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.RQST_CHNL_DCD                IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.USR_CCTN_MCTL_ID             IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.DOWNLOAD_YN                  IS 'OTP키다운로드여부(Y:다운, N:발급)';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.SYS_LAST_MOD_TS              IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_DTL_M.SYS_LAST_MOD_ID              IS '시스템최종변경ID';


/* ----------------------------------------------------------------------------------------------- */
/* TB_ATPASS_OTP_DOWNLOAD_H 모바일OTP다운로드이력
/* ----------------------------------------------------------------------------------------------- */
CREATE TABLE TB_ATPASS_OTP_DOWNLOAD_H
(
    OTP_SEQ_NO               VARCHAR2(12         )  NOT NULL           /* OTP일련번호                */
  , CUST_NO                  VARCHAR2(20         )  NOT NULL           /* 고객번호                   */
  , RQST_CHNL_DCD            VARCHAR2(20         )  NOT NULL           /* 매체구분코드               */
  , USR_CCTN_MCTL_ID         VARCHAR2(200        )  NOT NULL           /* 이용자접속기기ID           */
  , DOWNLOAD_REG_TS          VARCHAR2(17         )  NOT NULL           /* OTP키다운로드이력등록시각  */
  , DOWNLOAD_TRAN_NO         VARCHAR2(20         )  NOT NULL           /* OTP키다운로드이력거래번호  */
  , DOWNLOAD_YN              VARCHAR2(1          )  NOT NULL           /* OTP키다운로드여부(Y:다운,N:발급) */
  , SYS_LAST_MOD_TS          VARCHAR2(17         )  NOT NULL           /* 시스템최종변경일시         */
  , SYS_LAST_MOD_ID          VARCHAR2(50         )  NOT NULL           /* 시스템최종변경ID           */
) TABLESPACE TS_HFCA_D01;

CREATE UNIQUE INDEX IDX_ATPASS_OTP_DOWNLOAD_H_PK
    ON TB_ATPASS_OTP_DOWNLOAD_H (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, DOWNLOAD_REG_TS, DOWNLOAD_TRAN_NO) TABLESPACE TS_HFCA_I01;
--ALTER TABLE TB_ATPASS_OTP_DOWNLOAD_H
--    ADD CONSTRAINT IDX_ATPASS_OTP_DOWNLOAD_H_PK PRIMARY KEY (OTP_SEQ_NO, CUST_NO, RQST_CHNL_DCD, USR_CCTN_MCTL_ID, DOWNLOAD_REG_TS, DOWNLOAD_TRAN_NO) USING INDEX;

COMMENT ON TABLE   TB_ATPASS_OTP_DOWNLOAD_H                         IS '모바일OTP다운로드이력';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.OTP_SEQ_NO              IS 'OTP일련번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.CUST_NO                 IS '고객번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.RQST_CHNL_DCD           IS '매체구분코드';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.USR_CCTN_MCTL_ID        IS '이용자접속기기ID';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.DOWNLOAD_YN             IS 'OTP키다운로드여부(Y:다운, N:발급)';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.DOWNLOAD_REG_TS         IS 'OTP키다운로드이력등록시각';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.DOWNLOAD_TRAN_NO        IS 'OTP키다운로드이력거래번호';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.SYS_LAST_MOD_TS         IS '시스템최종변경일시';
COMMENT ON COLUMN  TB_ATPASS_OTP_DOWNLOAD_H.SYS_LAST_MOD_ID         IS '시스템최종변경ID';




